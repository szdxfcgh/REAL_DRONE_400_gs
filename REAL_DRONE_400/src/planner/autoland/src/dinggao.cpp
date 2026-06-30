
#include <ros/ros.h>
#include <geometry_msgs/PoseStamped.h>


geometry_msgs::PoseStamped msg;

double positionX, positionY, positionZ;
double orientationX, orientationY, orientationZ, orientationW;
geometry_msgs::PoseStamped odom_pose;
double delta_t;
void Odometry_Callback(const geometry_msgs::PoseStamped::ConstPtr& msg)
{
     odom_pose = *msg;
}

int main(int agrc,char **argv)
{
    ros::init(agrc,argv,"public_node");
    ros::NodeHandle nh;

    ros::Rate loop_rate(20);
    ros::Time start_time_ = ros::Time::now();
    ros::Publisher pub = nh.advertise<geometry_msgs::PoseStamped>("/mavros/setpoint_position/local", 20);
    ros::Subscriber sub = nh.subscribe<geometry_msgs::PoseStamped>( "/mavros/local_position/pose", 20, Odometry_Callback);
    int flag = 0;

    while(ros::ok())
    {
        ros::Time currentTime = ros::Time::now();
        msg.header.stamp = currentTime;
        msg.header.frame_id = "neu";

        positionX = 0;
        positionY = 0;
        positionZ = 1.0;

        if (odom_pose.pose.position.z < positionZ - 0.1 && flag == 0) {
            msg.pose.position.x = positionX;
            msg.pose.position.y = positionY;
            msg.pose.position.z = positionZ;
            start_time_ = currentTime;
        } else {
            flag = 1;
            //无人机到达悬停点开始计时

            delta_t = (currentTime - start_time_).toSec();


            //悬停20s
            if (delta_t < 10) {
                msg.pose.position.x = positionX;
                msg.pose.position.y = positionY;
                msg.pose.position.z = positionZ;
            }
           // 悬停20s后发送轨迹，持续时间25s
            else if (delta_t <= 15) {
                msg.pose.position.x = positionX;
                msg.pose.position.y = positionY - 0.1*(delta_t - 10);
                msg.pose.position.z = positionZ ;
            } 
        
            else if (delta_t <= 25) {
                msg.pose.position.x = positionX  + 0.15 * (delta_t - 15);
                msg.pose.position.y = positionY - 0.5 ;
                msg.pose.position.z = positionZ ;
            } 
            else if (delta_t <= 35) {
                msg.pose.position.x = positionX  + 1.5;
                msg.pose.position.y = positionY - 0.5 + 0.05 * (delta_t - 25);
                msg.pose.position.z = positionZ;
                }
            else {
                msg.pose.position.x = positionX  + 1.5;
                msg.pose.position.y = positionY;
                msg.pose.position.z = positionZ - 0.1 * (delta_t - 35);
            }

        }

        
        
        orientationX = 0.0;
        orientationY = 0.0;
        orientationZ = 0.0;
        orientationW = -1;

        msg.pose.orientation.x = orientationX;
        msg.pose.orientation.y = orientationY;
        msg.pose.orientation.z = orientationZ;
        msg.pose.orientation.w = orientationW;

        ROS_INFO("pose_send: %f , %f, %f", msg.pose.position.x, msg.pose.position.y, msg.pose.position.z);
        ROS_INFO("pose_local: %f , %f, %f", odom_pose.pose.position.x, odom_pose.pose.position.y, odom_pose.pose.position.z);
        ROS_INFO("orientation(x,y,z,w)_send: %f , %f, %f, %f", msg.pose.orientation.x, msg.pose.orientation.y, msg.pose.orientation.z, msg.pose.orientation.w);
        ROS_INFO("orientation(x,y,z,w)_local: %f , %f, %f, %f", odom_pose.pose.orientation.x, odom_pose.pose.orientation.y, odom_pose.pose.orientation.z, odom_pose.pose.orientation.w);
        ROS_INFO("time: %f",  delta_t);


        pub.publish(msg);
        
        ros::spinOnce();
       
        loop_rate.sleep();
    }

    return 0;
}
 



