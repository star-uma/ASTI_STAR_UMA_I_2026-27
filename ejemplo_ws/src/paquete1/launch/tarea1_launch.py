from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='turtlesim',
            executable='turtlesim_node',
            name='turtlesim',
            output = 'screen'
        )
        ,
        Node(
            package='paquete1',
            executable='tarea1',
            name='tarea1',
            output = 'screen'
            )
    ])