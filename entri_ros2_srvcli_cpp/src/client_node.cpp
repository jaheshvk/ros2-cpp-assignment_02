#include <chrono>
#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "entri_ros2_srvcli_cpp/srv/robot_task.hpp"

using namespace std::chrono_literals;
using RobotTask = entri_ros2_srvcli_cpp::srv::RobotTask;

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);

  std::shared_ptr<rclcpp::Node> node = rclcpp::Node::make_shared("robot_task_client");
  rclcpp::Client<RobotTask>::SharedPtr client =
    node->create_client<RobotTask>("allocate_robot_task");

  auto request = std::make_shared<RobotTask::Request>();
  request->task_id = 42;
  request->task_name = "Move_To_A";

  while (!client->wait_for_service(1s)) {
    if (!rclcpp::ok()) {
      RCLCPP_ERROR(rclcpp::get_logger("rclcpp"), "Interrupted while waiting for the service.");
      return 0;
    }
    RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "Service not available, waiting again...");
  }

  auto result = client->async_send_request(request);

  if (rclcpp::spin_until_future_complete(node, result) ==
      rclcpp::FutureReturnCode::SUCCESS)
  {
    auto response = result.get();
    RCLCPP_INFO(
      rclcpp::get_logger("rclcpp"),
      "Task allocation status: %s. Response: %s",
      response->success ? "True" : "False",
      response->task_response.c_str());
  } else {
    RCLCPP_ERROR(rclcpp::get_logger("rclcpp"), "Failed to call service allocate_robot_task");
  }

  rclcpp::shutdown();
  return 0;
}