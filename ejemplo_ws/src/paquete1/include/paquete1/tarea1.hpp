#include <geometry_msgs/msg/twist.hpp>
#include <std_msgs/msg/int32.hpp>
#include <rclcpp/rclcpp.hpp>
#include <chrono>

//Tarea1 es una clase que hereda de rclcpp::Node, lo que significa que es un nodo de ROS 2.

class Tarea1 : public rclcpp::Node {

public: //Miembros públicos de la clase Tarea1

    Tarea1(); //Constructor
    ~Tarea1(); //Destructor

    //Publicadores y suscriptores
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr pub_vel;
    rclcpp::Subscription<std_msgs::msg::Int32>::SharedPtr sub_ultrasonido;

    //Metodos publicos de esta clase
    void ultrasonido_callback(const std_msgs::msg::Int32::SharedPtr msg);
    
private: //Miembros privados de la clase Tarea1

  //Atributos y metodos privados de la clase Tarea1
  rclcpp::TimerBase::SharedPtr timer_;
  int contador = 0;
  bool flag = false;
  void timer_callback();
  geometry_msgs::msg::Twist vel_msg;
  
};