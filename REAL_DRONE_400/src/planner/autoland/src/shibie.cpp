#include <ros/ros.h>
#include <nav_msgs/Odometry.h>
#include <geometry_msgs/Point.h>

ros::Subscriber odom_sub;



void odomCallback(const nav_msgs::Odometry::ConstPtr& msg) {
    
    ROS_INFO("Start shibie!!");
    if ((msg->pose.pose.position.x <0.8 &&  msg->pose.pose.position.x > 0.5) && (msg->pose.pose.position.y <0.8 &&  msg->pose.pose.position.y > 0.5))
    {
        ROS_INFO("Enter OdomCallback");
    }
    
}


int main(int argc, char** argv) {
    ros::init(argc, argv, "shibie_node");
    ros::NodeHandle nh("~");
    
    odom_sub = nh.subscribe("/Odom_high_freq", 10, odomCallback);

    ros::spin();
    return 0;
}

