# MIT joint control command

# 指令时间戳
std_msgs/Header header

# 关节名称
string[] name

# 目标位置 (rad)
float64[] position

# 目标速度 (rad/s)
float64[] velocity

# 位置反馈增益 (Nm/rad)
float64[] kp

# 速度反馈增益 (Nm*s/rad)
float64[] kd

# 前馈力矩 (Nm)
float64[] tff
