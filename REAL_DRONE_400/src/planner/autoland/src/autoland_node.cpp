#include <ros/ros.h>
#include <nav_msgs/Odometry.h>
#include <quadrotor_msgs/TakeoffLand.h>
#include <geometry_msgs/Point.h>

ros::Publisher land_pub;
ros::Subscriber odom_sub;
bool landing_command_sent = false;


bool reached_goal = false;
const double POSITION_TOLERANCE = 1.2; // 位置容差(米)
const double SPEED_TOLERANCE = 0.3; // 速度容差(米/秒)

struct {
    double x = 0.0;
    double y = 0.0;
    double z = 0.5;
} final_goal;


void sendLandCommand() {
    ROS_INFO("Enter sendLandCommand");
    if (!landing_command_sent) {
        quadrotor_msgs::TakeoffLand msg;
        msg.takeoff_land_cmd = 2; // 2表示降落命令
        land_pub.publish(msg);
        ROS_INFO("Landing command have sent!!!");
        landing_command_sent = true;
    }
}

void odomCallback(const nav_msgs::Odometry::ConstPtr& msg) {
    ROS_INFO("Enter OdomCallback");

    if (landing_command_sent) return;

    // 计算当前位置与目标位置的距离
    double dx = msg->pose.pose.position.x - final_goal.x;
    double dy = msg->pose.pose.position.y - final_goal.y;
    // double dz = msg->pose.pose.position.z - final_goal.z;
    // double dist = sqrt(dx*dx + dy*dy + dz*dz);
    double dist = sqrt(dx*dx + dy*dy );
    ROS_INFO("dist = %.2f\n", dist);

    // 计算当前速度
    double vx = msg->twist.twist.linear.x;
    double vy = msg->twist.twist.linear.y;
    double vz = msg->twist.twist.linear.z;
    double speed = sqrt(vx*vx + vy*vy + vz*vz);
    ROS_INFO("speed = %.2f\n", speed);

    // 到达目标点
    if (dist < POSITION_TOLERANCE && speed < SPEED_TOLERANCE) 
    {
        if (!reached_goal) {
            reached_goal = true;
            ROS_INFO("Reached goal position, sending land command!");
            sendLandCommand();
        } 
    } 
    else 
    {
        // 未到达目标点
        if (reached_goal) {
            ROS_WARN("do not reach position!");
            reached_goal = false;
        }
    }
}

int main(int argc, char** argv) {
    ros::init(argc, argv, "auto_landing_node");
    ros::NodeHandle nh("~");
    
    ROS_INFO("Final goal position: (%.2f, %.2f, %.2f)", final_goal.x, final_goal.y, final_goal.z);

    odom_sub = nh.subscribe("/Odom_high_freq", 10, odomCallback);
    land_pub = nh.advertise<quadrotor_msgs::TakeoffLand>("/px4ctrl/takeoff_land", 1);

    ros::spin();
    return 0;
}
