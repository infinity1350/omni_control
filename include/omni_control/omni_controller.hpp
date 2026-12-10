#include <omni_control/kinematics.hpp>
#include <omni_control/odometry.hpp>
#include <omni_control/visiblity_control.h>
#include <omni_control/types.hpp>

#include <rclcpp/rclcpp.hpp>
#include <controller_interface/chainable_controller_interface.hpp>
#include <realtime_tools/realtime_publisher.hpp>
#include <nav_msgs/msg/odometry.hpp>

namespace omni_control
{
    class OmniController : public controller_interface::ChainableControllerInteface
    {
        public:
            OmniController();

            controller_interface::InterfaceConfiguration command_interface_configuration() override;
            controller_interface::InterfaceConfiguration state_interaface_configuration() override;

            controller_interface::return_type update(const rclcpp::Time & time, const rclcpp::Duration & period) override;

            controller_interface::Callback on_init() override;
            controller_interface::Callback on_configure(const rclcpp_lifecycle::State & state) override;
            controller_interface::Callback on_activate(const rclcpp_lifecycle::State & state) override;
            controller_interface::Callback on_deactivate(const rclcpp_lifecycle::State & state) override;
        
        private:
            
            bool on_set_chained_mode(bool chained_mode) override;
            Params params_;
            Odometry odometry_;
            
            //parameters from ROS for odometry
            
            rclcpp::Duration cmd_vel_timeout_ = rclcpp::Duration::from_seconds(0.5);
            Params param_;
            rclcpp::Time last_cmd_vel_time_;
            rclcpp::Time last

            std::shared_ptr <readtime_tools::RealtimePublisher<nav_msgs::msg::Odometry>> realtime_odometry_publisher_ = nullptr;
            nav_msgs::msg::Odometry odometry_message_;

            std::shared_ptr <realtime_tools::RealtimePublisher<tf2_msgs::msg::TFMessage>> realtime_odometry_transform_publisher_ = nullptr;
            tf2_msgs::msg::TFMessage odometry_tranform_message_;

            
            
        }
    }