#include <vector>
#include <ros/ros.h>
#include <geometry_msgs/PoseStamped.h>
#include <nav_msgs/Odometry.h>
#include <quadrotor_msgs/PositionCommand.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;



nav_msgs::Odometry msg;

double positionX, positionY, positionZ;
double orientationX, orientationY, orientationZ, orientationW;
nav_msgs::Odometry odom_pose;
double delta_t;
void Odometry_Callback(const nav_msgs::Odometry::ConstPtr& msg)
{
     odom_pose = *msg;
}


// 函数定义，读取 CSV 文件并返回一个包含数据的 vector
std::vector<double> readCSVToVector(const std::string& filePath) {
    std::ifstream file(filePath);  // 打开文件
    std::vector<double> data;      // 用于存储数据的向量

    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filePath << std::endl;
        return data;  // 如果文件打开失败，则返回空的 vector
    }

    std::string line;
    while (getline(file, line)) {
        std::stringstream ss(line);  // 创建字符串流
        std::string value;
        while (getline(ss, value, ',')) {
            try {
                double num = stod(value);  // 将字符串转换为 double
                data.push_back(num);       // 添加到向量中
            } catch (const std::invalid_argument& e) {
                std::cerr << "Invalid number found in file: " << value << std::endl;
                continue;  // 如果转换失败，跳过当前数字
            }
        }
    }

    file.close();  // 关闭文件
    return data;   // 返回包含数据的 vector
}

int main(int agrc,char **argv)
{
    ros::init(agrc,argv,"public_cmd");
    ros::NodeHandle nh;

    ros::Rate loop_rate(120);
    ros::Time start_time_ = ros::Time::now();
    // ros::Publisher pub_local = nh.advertise<geometry_msgs::PoseStamped>("/mavros/setpoint_position/local", 10);
    // ros::Publisher pub_raw = nh.advertise<quadrotor_msgs::PositionCommand>("/position_cmd", 500);
    ros::Publisher pub_raw = nh.advertise<quadrotor_msgs::PositionCommand>("/drone_0_planning/pos_cmd", 500);
    
    // ros::Subscriber sub = nh.subscribe<nav_msgs::Odometry>( "/Odom_high_freq", 10, Odometry_Callback);
    ros::Subscriber sub = nh.subscribe<nav_msgs::Odometry>( "/drone_0_odom_visualization/pose", 10, Odometry_Callback);




    int flag = 0;
    int cnt = 0;
    std::string z_pos_filePath = "src/realflight_modules/px4ctrl/data/pos_z.csv";  // 文件路径
    std::vector<double> z_data = readCSVToVector(z_pos_filePath);  // 调用函数并获取数据
    std::string z_vec_filePath = "src/realflight_modules/px4ctrl/data/vel_z.csv";  
    std::vector<double> z_vec = readCSVToVector(z_vec_filePath);     
    std::string z_acc_filePath = "src/realflight_modules/px4ctrl/data/acc_z.csv";  
    std::vector<double> z_acc = readCSVToVector(z_acc_filePath); 

    std::string x_pos_filePath = "src/realflight_modules/px4ctrl/data/pos_x.csv";  // 文件路径
    std::vector<double> x_data = readCSVToVector(x_pos_filePath);  // 调用函数并获取数据
    std::string x_vec_filePath = "src/realflight_modules/px4ctrl/data/vel_x.csv";  
    std::vector<double> x_vec = readCSVToVector(x_vec_filePath);     
    std::string x_acc_filePath = "src/realflight_modules/px4ctrl/data/acc_x.csv";  
    std::vector<double> x_acc = readCSVToVector(x_acc_filePath); 

    std::string y_pos_filePath = "src/realflight_modules/px4ctrl/data/pos_y.csv";  // 文件路径
    std::vector<double> y_data = readCSVToVector(y_pos_filePath);  // 调用函数并获取数据
    std::string y_vec_filePath = "src/realflight_modules/px4ctrl/data/vel_y.csv";  
    std::vector<double> y_vec = readCSVToVector(y_vec_filePath);     
    std::string y_acc_filePath = "src/realflight_modules/px4ctrl/data/acc_y.csv";  
    std::vector<double> y_acc = readCSVToVector(y_acc_filePath); 
  
    while(ros::ok())
    {
        ros::Time time_now = ros::Time::now();
        quadrotor_msgs::PositionCommand cmd;
        geometry_msgs::PoseStamped pre_cmd;
        pre_cmd.header.stamp = time_now;
        // pre_cmd.stamp = "world";
        cmd.header.stamp = time_now;
        cmd.header.frame_id = "world";
        cmd.trajectory_flag = 1;
        cmd.trajectory_id = 0;
        if(flag < 30 ){
            positionX = odom_pose.pose.pose.position.x;
            positionY = odom_pose.pose.pose.position.y;
            positionZ = odom_pose.pose.pose.position.z;
            flag++;
        ROS_INFO("pose_local: %f , %f, %f", odom_pose.pose.pose.position.x, odom_pose.pose.pose.position.y, odom_pose.pose.pose.position.z);
            }
       
        cmd.position.x = x_data[cnt] + positionX;
        cmd.position.y = y_data[cnt] + positionY;
        cmd.position.z = z_data[cnt];

        cmd.velocity.x = x_vec[cnt];
        cmd.velocity.y = y_vec[cnt];
        cmd.velocity.z = z_vec[cnt];

        cmd.acceleration.x = x_acc[cnt];
        cmd.acceleration.y = y_acc[cnt];
        cmd.acceleration.z = z_acc[cnt];
        if(cnt < 3281){
            cnt++;
        }
        cmd.yaw = 0;
        cmd.yaw_dot = 0;

        // last_yaw_ = cmd.yaw;

        pub_raw.publish(cmd);

        // ROS_INFO("pose_sendzq2: %f , %f, %f", cmd.position.x, cmd.position.y, cmd.position.z);
        ROS_INFO("pose_sendzq2: x:%.2f, y:%.2f, z:%.2f", cmd.position.x, cmd.position.y, cmd.position.z);
        // ROS_INFO("time: %f",  cnt );
        ROS_INFO("count: %n",  cnt );
        // ROS_INFO(odom_pose.pose.position.x);
        ros::spinOnce();
       
        loop_rate.sleep();
    }

    return 0;
}
 



