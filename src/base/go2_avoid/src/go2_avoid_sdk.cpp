#include <iostream>
#include <cstdlib>
#include <string>
#include <unitree/robot/go2/obstacles_avoid/obstacles_avoid_client.hpp>

using namespace unitree::common;
using namespace unitree::robot;
using namespace unitree::robot::go2;

class Avoid_SDK : public ObstaclesAvoidClient
{
public:
    Avoid_SDK()
    {
        this->SetTimeout(5.0f);
        this->Init();
        this->SwitchGet(this->avoid_state_);
    }

    int32_t AvoidSwitch(const bool request)
    {
        try
        {
            if (this->AvoidStateGet() != request)
            {
                this->SwitchSet(request);
                printf("Switch Avoid-Mode to %s Success!\n", request ? "true" : "false");
            }
            else
            {
                printf("Current Avoid-Mode is already in %s. No need to change.\n", request ? "true" : "false");
            }
            return 0;
        }
        catch (const std::exception& e)
        {
            printf("Avoid Switch Error: %s\n", e.what());
            printf("Switch Avoid-Mode to f%s Failed!\n", request ? "true" : "false");
            return 1;
        }
    }

    bool AvoidStateGet()
    {
        try
        {
            this->SwitchGet(this->avoid_state_);
            return this->avoid_state_;
        }
        catch (const std::exception& e)
        {
            printf("Avoid State Get Error: %s\n", e.what());
            return false;
        }
    }

private:
    bool avoid_state_ = true;
};

int main(const int argc, const char** argv)
{
    bool avoid_state = true;
    if (argc > 1)
    {
        std::string arg = argv[1];
        std::transform(arg.begin(), arg.end(), arg.begin(),
                       [](unsigned char c) { return std::tolower(c); });

        if (arg == "0" || arg == "false" || arg == "off" || arg == "disable")
        {
            avoid_state = false;
        }
        else if (arg == "1" || arg == "true" || arg == "on" || arg == "enable")
        {
            avoid_state = true;
        }
        else
        {
            std::cerr << "[go2_avoid_sdk] Unknown arg: " << arg
                << ", use true/false/on/off, defaulting to enable=true\n";
        }
    }
    std::string net_if = "eno1";
    if (const char* env_if = std::getenv("UNITREE_NET_IF"))
    {
        if (*env_if != '\0')
        {
            net_if = env_if;
        }
    }
    if (argc > 2)
    {
        net_if = argv[2];
    }
    unitree::robot::ChannelFactory::Instance()->Init(0, net_if);
    Avoid_SDK avoid;
    avoid.AvoidSwitch(avoid_state);
    return 0;
}
