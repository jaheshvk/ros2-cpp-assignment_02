#include <memory>
#include <string>
#include "rclcpp/rclcpp.hpp"
#include "entri_ros2_srvcli_cpp/srv/robot_task.hpp"

using RobotTask = entri_ros2_srvcli_cpp::srv::RobotTask;

void allocate_task(
  const std::shared_ptr<RobotTask::Request> request,
  std::shared_ptr<RobotTask::Response> response)
{
  RCLCPP_INFO(
    rclcpp::get_logger("rclcpp"),
    "Incoming request\ntask_id: %d\ntask_name: %s",
    request->task_id, request->task_name.c_str());

  if (request->task_id % 2 == 0) {
    response->success = true;
    response->task_response = "Task " + request->task_name + " allocated successfully.";
  } else {
    response->success = false;
    response->task_response = "Task " + request->task_name + " rejected.";
  }
}

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);

  std::shared_ptr<rclcpp::Node> node = rclcpp::Node::make_shared("robot_task_service");
  rclcpp::Service<RobotTask>::SharedPtr service =
    node->create_service<RobotTask>("allocate_robot_task", &allocate_task);

  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}