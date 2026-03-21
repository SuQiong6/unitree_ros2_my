#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/point_cloud2.hpp>
#include <std_srvs/srv/trigger.hpp>

#include <sensor_msgs/point_cloud2_iterator.hpp>

#include <pcl/point_cloud.h>
#include <pcl/point_types.h>
#include <pcl/io/pcd_io.h>
#include <pcl/filters/voxel_grid.h>
#include <pcl/filters/passthrough.h>
#include <pcl/filters/statistical_outlier_removal.h>
#include <pcl/filters/radius_outlier_removal.h>
#include <pcl/filters/filter.h>

#include <mutex>
#include <string>
#include <cmath>

static bool has_field(const sensor_msgs::msg::PointCloud2 &msg, const std::string &name) {
  for (const auto &f : msg.fields) {
    if (f.name == name) return true;
  }
  return false;
}

class WorldCloudSaver : public rclcpp::Node {
public:
  WorldCloudSaver() : Node("world_cloud_saver") {
    topic_ = declare_parameter<std::string>("topic", "/fastlio2/world_cloud");
    output_pcd_ = declare_parameter<std::string>("output_pcd", "/home/wizard/map/final_world_cloud_xyzi.pcd");

    // Basic filters (recommended for mapping->nav2)
    voxel_leaf_ = declare_parameter<double>("voxel_leaf", 0.08); // 8cm
    z_min_ = declare_parameter<double>("z_min", -0.5);
    z_max_ = declare_parameter<double>("z_max",  2.5);
    crop_radius_xy_ = declare_parameter<double>("crop_radius_xy", 0.0); // 0 disable

    // Keep memory stable
    downsample_every_n_ = declare_parameter<int>("downsample_every_n", 20);

    // Outlier removal (kill random flying points)
    use_sor_ = declare_parameter<bool>("use_sor", true);
    sor_mean_k_ = declare_parameter<int>("sor_mean_k", 20);
    sor_stddev_ = declare_parameter<double>("sor_stddev", 2.0);

    use_ror_ = declare_parameter<bool>("use_ror", false);
    ror_radius_ = declare_parameter<double>("ror_radius", 0.20);
    ror_min_neighbors_ = declare_parameter<int>("ror_min_neighbors", 3);

    map_.reset(new pcl::PointCloud<pcl::PointXYZI>());

    sub_ = create_subscription<sensor_msgs::msg::PointCloud2>(
      topic_, rclcpp::SensorDataQoS(),
      std::bind(&WorldCloudSaver::on_cloud, this, std::placeholders::_1)
    );

    srv_ = create_service<std_srvs::srv::Trigger>(
      "save_map",
      std::bind(&WorldCloudSaver::on_save, this, std::placeholders::_1, std::placeholders::_2)
    );

    RCLCPP_INFO(get_logger(), "Subscribing: %s", topic_.c_str());
    RCLCPP_INFO(get_logger(), "Output PCD:   %s", output_pcd_.c_str());
    RCLCPP_INFO(get_logger(),
                "voxel_leaf=%.3f, z=[%.2f, %.2f], crop_radius_xy=%.2f, downsample_every_n=%d",
                voxel_leaf_, z_min_, z_max_, crop_radius_xy_, downsample_every_n_);
    RCLCPP_INFO(get_logger(),
                "SOR=%d(mean_k=%d,std=%.2f), ROR=%d(radius=%.2f,min_n=%d)",
                (int)use_sor_, sor_mean_k_, sor_stddev_,
                (int)use_ror_, ror_radius_, ror_min_neighbors_);
    RCLCPP_INFO(get_logger(), "Save: ros2 service call /save_map std_srvs/srv/Trigger {}");
  }

private:
  void on_cloud(const sensor_msgs::msg::PointCloud2::SharedPtr msg) {
    // Validate required fields
    if (!has_field(*msg, "x") || !has_field(*msg, "y") || !has_field(*msg, "z")) {
      RCLCPP_WARN_THROTTLE(get_logger(), *get_clock(), 2000, "Missing x/y/z fields!");
      return;
    }
    if (!has_field(*msg, "intensity")) {
      RCLCPP_WARN_THROTTLE(get_logger(), *get_clock(), 2000,
                           "No intensity field found. Will save intensity=0.");
    }

    // Log fields once (useful for debugging)
    if (!logged_fields_) {
      logged_fields_ = true;
      RCLCPP_INFO(get_logger(), "fields.size()=%zu, point_step=%u, row_step=%u",
                  msg->fields.size(), msg->point_step, msg->row_step);
      for (const auto &f : msg->fields) {
        RCLCPP_INFO(get_logger(), " field: %s offset=%u datatype=%u count=%u",
                    f.name.c_str(), f.offset, f.datatype, f.count);
      }
    }

    pcl::PointCloud<pcl::PointXYZI> cloud;
    cloud.reserve(static_cast<size_t>(msg->width) * static_cast<size_t>(msg->height));

    sensor_msgs::PointCloud2ConstIterator<float> it_x(*msg, "x");
    sensor_msgs::PointCloud2ConstIterator<float> it_y(*msg, "y");
    sensor_msgs::PointCloud2ConstIterator<float> it_z(*msg, "z");

    // intensity is float32 in your message, safe to iterate as float
    std::unique_ptr<sensor_msgs::PointCloud2ConstIterator<float>> it_i;
    if (has_field(*msg, "intensity")) {
      it_i.reset(new sensor_msgs::PointCloud2ConstIterator<float>(*msg, "intensity"));
    }

    for (; it_x != it_x.end(); ++it_x, ++it_y, ++it_z) {
      pcl::PointXYZI p;
      p.x = *it_x;
      p.y = *it_y;
      p.z = *it_z;
      p.intensity = it_i ? **it_i : 0.0f;
      if (it_i) ++(*it_i);

      // finite check
      if (!std::isfinite(p.x) || !std::isfinite(p.y) || !std::isfinite(p.z)) continue;

      cloud.points.push_back(p);
    }

    cloud.width = static_cast<uint32_t>(cloud.points.size());
    cloud.height = 1;
    cloud.is_dense = false;

    if (cloud.empty()) return;

    // Remove NaN (extra safety)
    std::vector<int> idx;
    pcl::removeNaNFromPointCloud(cloud, cloud, idx);

    // Z pass-through
    if (z_min_ < z_max_) {
      pcl::PassThrough<pcl::PointXYZI> pass;
      pass.setInputCloud(cloud.makeShared());
      pass.setFilterFieldName("z");
      pass.setFilterLimits((float)z_min_, (float)z_max_);
      pcl::PointCloud<pcl::PointXYZI> tmp;
      pass.filter(tmp);
      cloud.swap(tmp);
    }

    // XY radius crop (strongly recommended to kill far flying points)
    if (crop_radius_xy_ > 0.0) {
      pcl::PointCloud<pcl::PointXYZI> tmp;
      tmp.reserve(cloud.size());
      const double r2 = crop_radius_xy_ * crop_radius_xy_;
      for (const auto &p : cloud.points) {
        const double d2 = (double)p.x * p.x + (double)p.y * p.y;
        if (d2 <= r2) tmp.points.push_back(p);
      }
      tmp.width = static_cast<uint32_t>(tmp.points.size());
      tmp.height = 1;
      tmp.is_dense = false;
      cloud.swap(tmp);
    }

    // Voxel downsample current frame
    if (voxel_leaf_ > 0.0) {
      pcl::VoxelGrid<pcl::PointXYZI> vg;
      vg.setInputCloud(cloud.makeShared());
      vg.setLeafSize((float)voxel_leaf_, (float)voxel_leaf_, (float)voxel_leaf_);
      pcl::PointCloud<pcl::PointXYZI> tmp;
      vg.filter(tmp);
      cloud.swap(tmp);
    }

    // Outlier filters
    if (use_sor_ && cloud.size() > 50) {
      pcl::StatisticalOutlierRemoval<pcl::PointXYZI> sor;
      sor.setInputCloud(cloud.makeShared());
      sor.setMeanK(sor_mean_k_);
      sor.setStddevMulThresh(sor_stddev_);
      pcl::PointCloud<pcl::PointXYZI> tmp;
      sor.filter(tmp);
      cloud.swap(tmp);
    }

    if (use_ror_ && cloud.size() > 50) {
      pcl::RadiusOutlierRemoval<pcl::PointXYZI> ror;
      ror.setInputCloud(cloud.makeShared());
      ror.setRadiusSearch((float)ror_radius_);
      ror.setMinNeighborsInRadius(ror_min_neighbors_);
      pcl::PointCloud<pcl::PointXYZI> tmp;
      ror.filter(tmp);
      cloud.swap(tmp);
    }

    // Merge into global map
    {
      std::lock_guard<std::mutex> lk(mtx_);
      *map_ += cloud;
      frame_count_++;

      // Periodically downsample merged map
      if (downsample_every_n_ > 0 &&
          (frame_count_ % (size_t)downsample_every_n_ == 0) &&
          voxel_leaf_ > 0.0 &&
          map_->size() > 1000) {
        pcl::VoxelGrid<pcl::PointXYZI> vg;
        vg.setInputCloud(map_);
        vg.setLeafSize((float)voxel_leaf_, (float)voxel_leaf_, (float)voxel_leaf_);
        pcl::PointCloud<pcl::PointXYZI> tmp;
        vg.filter(tmp);
        map_->swap(tmp);
      }
    }

    if (frame_count_ % 20 == 0) {
      std::lock_guard<std::mutex> lk(mtx_);
      RCLCPP_INFO(get_logger(), "frames=%zu, map_points=%zu", frame_count_, map_->size());
    }
  }

  void on_save(const std::shared_ptr<std_srvs::srv::Trigger::Request> /*req*/,
               std::shared_ptr<std_srvs::srv::Trigger::Response> res) {
    bool ok = try_save();
    res->success = ok;
    res->message = ok ? ("Saved to " + output_pcd_) : "Save failed (see logs)";
  }

  bool try_save() {
    pcl::PointCloud<pcl::PointXYZI>::Ptr copy(new pcl::PointCloud<pcl::PointXYZI>());
    {
      std::lock_guard<std::mutex> lk(mtx_);
      if (!map_ || map_->empty()) {
        RCLCPP_WARN(get_logger(), "Map is empty, nothing to save.");
        return false;
      }
      *copy = *map_;
    }

    int ret = pcl::io::savePCDFileBinary(output_pcd_, *copy);
    if (ret == 0) {
      RCLCPP_INFO(get_logger(), "Saved PCD: %s (points=%zu)", output_pcd_.c_str(), copy->size());
      return true;
    }
    RCLCPP_ERROR(get_logger(), "savePCDFileBinary failed (ret=%d): %s", ret, output_pcd_.c_str());
    return false;
  }

private:
  std::string topic_;
  std::string output_pcd_;

  double voxel_leaf_;
  double z_min_, z_max_;
  double crop_radius_xy_;
  int downsample_every_n_;

  bool use_sor_;
  int sor_mean_k_;
  double sor_stddev_;

  bool use_ror_;
  double ror_radius_;
  int ror_min_neighbors_;

  bool logged_fields_{false};

  rclcpp::Subscription<sensor_msgs::msg::PointCloud2>::SharedPtr sub_;
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr srv_;

  pcl::PointCloud<pcl::PointXYZI>::Ptr map_;
  std::mutex mtx_;
  size_t frame_count_{0};
};

int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<WorldCloudSaver>());
  rclcpp::shutdown();
  return 0;
}