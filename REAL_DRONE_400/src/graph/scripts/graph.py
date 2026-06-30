#!/usr/bin/env python
import rospy
import serial
from serial.serialutil import SerialException
from nav_msgs.msg import Odometry

class OdomSerialNode:
    def __init__(self):
        # 初始化ROS节点
        rospy.init_node('odom_serial_node')
        
        # 串口配置（请根据实际情况修改端口和波特率）
        self.serial_port = '/dev/ttyUSB0'  # Linux示例，Windows改为'COM4'
        self.baudrate = 115200
        self.ser = None
        
        # 初始化串口
        self.init_serial()
        
        # 订阅Odom话题
        rospy.Subscriber('/Odom_high_freq', Odometry, self.odom_callback)
        
        # 发送控制变量
        self.send_start_time = None
        self.send_duration = rospy.Duration(1.0)  # 1秒持续时间
        self.current_command = None
        
        rospy.loginfo("Odom Serial Node 已启动")
    
    def init_serial(self):
        try:
            self.ser = serial.Serial(self.serial_port, self.baudrate, timeout=1)
            rospy.loginfo(f"串口已打开: {self.serial_port}")
        except serial.SerialException as e:
            rospy.logerr(f"串口打开失败: {e}")
            self.ser = None
    
    def odom_callback(self, msg):
        x = msg.pose.pose.position.x
        y = msg.pose.pose.position.y
        
        # 检查位置并设置发送命令
        if 0.9 < round(x, 1) < 1.1 and -0.2 < round(y, 1) < 0.2:
            self.current_command = 0x11
            self.send_start_time = rospy.Time.now()
            rospy.loginfo("检测到位置 (1.0,0)，开始发送 0x11")
        elif 1.7 < round(x, 1) < 1.9 and -0.2 < round(y, 1) < 0.2:
            self.current_command = 0x99
            self.send_start_time = rospy.Time.now()
            rospy.loginfo("检测到位置 (1.8,0)，开始发送 0x99")
    
    def send_serial_data(self):
        rate = rospy.Rate(10)  # 10Hz
        while not rospy.is_shutdown():
            if self.ser and self.current_command and self.send_start_time:
                # 检查是否仍在发送持续时间内
                if (rospy.Time.now() - self.send_start_time) < self.send_duration:
                    try:
                        self.ser.write(bytes([self.current_command]))
                        rospy.logdebug(f"发送: 0x{self.current_command:02X}")
                    except serial.SerialException as e:
                        rospy.logerr(f"串口发送失败: {e}")
                else:
                    self.current_command = None
                    rospy.loginfo("发送完成")
            rate.sleep()
    
    def run(self):
        self.send_serial_data()
    
    def __del__(self):
        if self.ser and self.ser.is_open:
            self.ser.close()
            rospy.loginfo("串口已关闭")

if __name__ == '__main__':
    try:
        node = OdomSerialNode()
        node.run()
    except rospy.ROSInterruptException:
        pass