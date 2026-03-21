import numpy as np
import cv2

# 1. 读 matrix（假设是 ASCII txt）
mat = np.loadtxt("raster_matrix.txt")

# 2. 把 NaN / 空值处理一下（如果有）
mat = np.nan_to_num(mat, nan=1.5)

# 3. 归一化到 0~255
vmin, vmax = mat.min(), mat.max()
img = ((mat - vmin) / (vmax - vmin) * 255).astype(np.uint8)

# 4. 保存真正的灰度图
cv2.imwrite("map_height.png", img)
