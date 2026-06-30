cmake_minimum_required(VERSION 2.8.3)
project(autoland)


find_package(catkin REQUIRED COMPONENTS
  roscpp
  std_msgs
  nav_msgs
  quadrotor_msgs
  geometry_msgs
)


catkin_package(
  INCLUDE_DIRS include
  LIBRARIES autoland 
  CATKIN_DEPENDS roscpp std_msgs nav_msgs quadrotor_msgs geometry_msgs
)

include_directories(
  include
  ${catkin_INCLUDE_DIRS} ${PROJECT_SOURCE_DIR}/include
)
add_executable (dinggao src/dinggao.cpp )
target_link_libraries(dinggao
  ${catkin_LIBRARIES})

add_executable(autoland_node src/autoland_node.cpp)
target_link_libraries(autoland_node
 ${catkin_LIBRARIES}
 )


 add_executable(shibie src/shibie.cpp)
 
target_link_libraries(shibie
 ${catkin_LIBRARIES}
 )


