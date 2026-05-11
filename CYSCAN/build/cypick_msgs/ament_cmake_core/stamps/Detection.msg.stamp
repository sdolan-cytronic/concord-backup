# Detection message for detected objects with full 6DOF pose
#added class_id
string class_id
# Confidence score from inference model
float32 confidence

# Bounding box in image coordinates (pixels)
int32 rect_x          # Top-left corner x
int32 rect_y          # Top-left corner y
int32 rect_width      # Width in pixels
int32 rect_height     # Height in pixels

# Center point in image coordinates (pixels)
float32 center_x
float32 center_y

# Depth at center point (meters)
float32 depth

# surface stats for suction picking
float32 flatness_score
float32 normal_score

# 3D position in base_link frame (meters)
float32 base_x
float32 base_y
float32 base_z

# Physical dimensions of object (meters)
float32 physical_width
float32 physical_height

# Full 6DOF pose in base_link frame
# Position: centroid of fitted plane
# Orientation: z-axis aligned with surface normal
geometry_msgs/Pose pose