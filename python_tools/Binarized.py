import cv2

# 读灰度图
img = cv2.imread("map_height.png", cv2.IMREAD_GRAYSCALE)

# 阈值（这个值很关键）
# 经验值：200~230 之间
_, occ = cv2.threshold(img, 220, 255, cv2.THRESH_BINARY)

# Nav2 习惯：黑=障碍，白=可走
# occ = 255 - occ

cv2.imwrite("map.png", occ)
