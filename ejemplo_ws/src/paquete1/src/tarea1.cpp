#include "paquete1/tarea1.hpp"


// Constructor de la clase Tarea1
Tarea1::Tarea1() : Node("tarea1")
{
    // Inicialización de publicadores y suscriptores
    pub_vel = this->create_publisher<geometry_msgs::msg::Twist>("turtle1/cmd_vel", 10);
    sub_ultrasonido = this->create_subscription<std_msgs::msg::Int32>("sub_ultrasonido", 10, 
                        std::bind(&Tarea1::ultrasonido_callback, this, std::placeholders::_1));

    // Inicialización de la estructura de mensaje de velocidad
    vel_msg.linear.x =0.0;
    vel_msg.angular.z = 0.0;
    contador = 0;
    // Inicialización del temporizador para llamar a timer_callback cada segundo
    timer_ = this->create_wall_timer(
            std::chrono::seconds(1),
            std::bind(&Tarea1::timer_callback, this));

}

// Destructor de la clase Tarea1
Tarea1::~Tarea1()
{
    // Destructor implementation (if needed)
}

// Timer
void Tarea1::timer_callback()
{  
   
    if(contador > 20)
    {
        flag = false;
        vel_msg.linear.x =0.0;
        vel_msg.angular.z = 0.0;
    }else
    {
        vel_msg.linear.x = 1.0;
        vel_msg.angular.z = 0.5;
        contador++;
    }
    

    Tarea1::pub_vel->publish(vel_msg);
    
}

// Funcion de callback para el suscriptor
void Tarea1::ultrasonido_callback(const std_msgs::msg::Int32::SharedPtr msg)
{
    RCLCPP_INFO(this->get_logger(), "Received message: %d", msg->data);
    if(msg->data == 0)
    {
        flag = true;
        contador = 0;
    }
}


// Main function
int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<Tarea1>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}