from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, OpaqueFunction, SetEnvironmentVariable
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node
from launch_ros.parameter_descriptions import ParameterValue
from ament_index_python.packages import get_package_share_directory

import os
from pathlib import Path


def _resolve_sdk_root():
    launch_file = Path(__file__).resolve()
    # source tree: .../wrappers/ros2/src/mynteye_wrapper_d/launch/mynteye.launch.py
    source_sdk = launch_file.parents[4]
    if (source_sdk / '_install' / 'lib').exists():
        return str(source_sdk)
    env_root = os.environ.get('MYNTEYE_SDK_ROOT', '')
    if env_root and Path(env_root).exists():
        return env_root
    return str(source_sdk)


def _clean_ld_library_path(sdk_root):
    parts = []
    for sub in ('_install/lib', '_install/lib/3rdparty', '_output/lib/3rdparty'):
        p = os.path.join(sdk_root, sub)
        if os.path.isdir(p):
            parts.append(p)

    existing = os.environ.get('LD_LIBRARY_PATH', '')
    for entry in existing.split(':'):
        if not entry:
            continue
        low = entry.lower()
        if 'anaconda' in low or 'miniconda' in low or '/conda/' in low:
            continue
        if entry not in parts:
            parts.append(entry)
    return ':'.join(parts)


def _setup(context, *args, **kwargs):
    sdk_root = _resolve_sdk_root()
    ld_path = _clean_ld_library_path(sdk_root)

    pi = 3.1415926535897932
    pi_2 = 1.5707963267948966

    mynteye = LaunchConfiguration('mynteye').perform(context)
    base_frame = LaunchConfiguration('base_frame').perform(context)
    left_mono_frame = LaunchConfiguration('left_mono_frame').perform(context)
    left_color_frame = LaunchConfiguration('left_color_frame').perform(context)
    right_mono_frame = LaunchConfiguration('right_mono_frame').perform(context)
    right_color_frame = LaunchConfiguration('right_color_frame').perform(context)
    depth_frame = LaunchConfiguration('depth_frame').perform(context)
    points_frame = LaunchConfiguration('points_frame').perform(context)
    imu_frame = LaunchConfiguration('imu_frame').perform(context)
    temp_frame = LaunchConfiguration('temp_frame').perform(context)
    imu_frame_processed = LaunchConfiguration('imu_frame_processed').perform(context)

    pkg_share = get_package_share_directory('mynteye_wrapper_d')
    params_file = os.path.join(pkg_share, 'config', 'mynteye.yaml')

    def optical_tf(name, child_frame):
        return Node(
            package='tf2_ros',
            executable='static_transform_publisher',
            name=name,
            arguments=[
                '--x', '0', '--y', '0', '--z', '0',
                '--yaw', str(-pi_2), '--pitch', '0', '--roll', str(-pi_2),
                '--frame-id', base_frame,
                '--child-frame-id', child_frame,
            ],
        )

    def imu_tf(name, child_frame):
        return Node(
            package='tf2_ros',
            executable='static_transform_publisher',
            name=name,
            arguments=[
                '--x', '0', '--y', '0', '--z', '0',
                '--yaw', str(pi), '--pitch', '0', '--roll', str(pi_2),
                '--frame-id', base_frame,
                '--child-frame-id', child_frame,
            ],
        )

    override_params = {
        'dev_index': ParameterValue(LaunchConfiguration('dev_index'), value_type=int),
        'framerate': ParameterValue(LaunchConfiguration('framerate'), value_type=int),
        'dev_mode': ParameterValue(LaunchConfiguration('dev_mode'), value_type=int),
        'color_mode': ParameterValue(LaunchConfiguration('color_mode'), value_type=int),
        'depth_mode': ParameterValue(LaunchConfiguration('depth_mode'), value_type=int),
        'stream_mode': ParameterValue(LaunchConfiguration('stream_mode'), value_type=int),
        'color_stream_format': ParameterValue(LaunchConfiguration('color_stream_format'), value_type=int),
        'depth_stream_format': ParameterValue(LaunchConfiguration('depth_stream_format'), value_type=int),
        'depth_type': ParameterValue(LaunchConfiguration('depth_type'), value_type=int),
        'ir_intensity': ParameterValue(LaunchConfiguration('ir_intensity'), value_type=int),
        'points_frequency': ParameterValue(LaunchConfiguration('points_frequency'), value_type=int),
        'points_factor': ParameterValue(LaunchConfiguration('points_factor'), value_type=float),
        'gravity': ParameterValue(LaunchConfiguration('gravity'), value_type=float),
        'state_ae': ParameterValue(LaunchConfiguration('state_ae'), value_type=bool),
        'state_awb': ParameterValue(LaunchConfiguration('state_awb'), value_type=bool),
        'ir_depth_only': ParameterValue(LaunchConfiguration('ir_depth_only'), value_type=bool),
        'imu_timestamp_align': ParameterValue(LaunchConfiguration('imu_timestamp_align'), value_type=bool),
        'base_frame_id': base_frame,
        'left_mono_frame': left_mono_frame,
        'left_color_frame': left_color_frame,
        'right_mono_frame': right_mono_frame,
        'right_color_frame': right_color_frame,
        'depth_frame': depth_frame,
        'points_frame': points_frame,
        'imu_frame': imu_frame,
        'temp_frame': temp_frame,
        'imu_frame_processed': imu_frame_processed,
        'left_mono_topic': LaunchConfiguration('left_mono_topic'),
        'left_color_topic': LaunchConfiguration('left_color_topic'),
        'right_mono_topic': LaunchConfiguration('right_mono_topic'),
        'right_color_topic': LaunchConfiguration('right_color_topic'),
        'depth_topic': LaunchConfiguration('depth_topic'),
        'points_topic': LaunchConfiguration('points_topic'),
        'imu_topic': LaunchConfiguration('imu_topic'),
        'temp_topic': LaunchConfiguration('temp_topic'),
        'imu_processed_topic': LaunchConfiguration('imu_processed_topic'),
        'mesh_file': LaunchConfiguration('mesh_file'),
    }

    return [
        SetEnvironmentVariable('LD_LIBRARY_PATH', ld_path),
        optical_tf('b2l_m_broadcaster', left_mono_frame),
        optical_tf('b2l_c_broadcaster', left_color_frame),
        optical_tf('b2r_m_broadcaster', right_mono_frame),
        optical_tf('b2r_c_broadcaster', right_color_frame),
        optical_tf('b2d_broadcaster', depth_frame),
        optical_tf('b2p_broadcaster', points_frame),
        imu_tf('b2imu_broadcaster', imu_frame),
        imu_tf('b2temp_broadcaster', temp_frame),
        imu_tf('b2imu_processed_broadcaster', imu_frame_processed),
        Node(
            package='mynteye_wrapper_d',
            executable='mynteye_wrapper_d_node',
            name='mynteye_wrapper_d',
            output='screen',
            parameters=[params_file, override_params],
        ),
    ]


def generate_launch_description():
    mynteye = LaunchConfiguration('mynteye')

    return LaunchDescription([
        DeclareLaunchArgument('mynteye', default_value='mynteye'),
        DeclareLaunchArgument('dev_index', default_value='0'),
        DeclareLaunchArgument('framerate', default_value='30'),
        DeclareLaunchArgument('dev_mode', default_value='2'),
        DeclareLaunchArgument('color_mode', default_value='0'),
        DeclareLaunchArgument('depth_mode', default_value='0'),
        DeclareLaunchArgument('stream_mode', default_value='2'),
        DeclareLaunchArgument('color_stream_format', default_value='1'),
        DeclareLaunchArgument('depth_stream_format', default_value='1'),
        DeclareLaunchArgument('depth_type', default_value='0'),
        DeclareLaunchArgument('state_ae', default_value='true'),
        DeclareLaunchArgument('state_awb', default_value='true'),
        DeclareLaunchArgument('ir_intensity', default_value='4'),
        DeclareLaunchArgument('ir_depth_only', default_value='false'),
        DeclareLaunchArgument('imu_timestamp_align', default_value='true'),
        DeclareLaunchArgument('points_frequency', default_value='10'),
        DeclareLaunchArgument('points_factor', default_value='1000.0'),
        DeclareLaunchArgument('gravity', default_value='9.8'),
        DeclareLaunchArgument('mesh_file', default_value='D-0315.obj'),
        DeclareLaunchArgument('base_frame', default_value=[mynteye, '_link_frame']),
        DeclareLaunchArgument('left_mono_frame', default_value=[mynteye, '_left_mono_frame']),
        DeclareLaunchArgument('left_color_frame', default_value=[mynteye, '_left_color_frame']),
        DeclareLaunchArgument('right_mono_frame', default_value=[mynteye, '_right_mono_frame']),
        DeclareLaunchArgument('right_color_frame', default_value=[mynteye, '_right_color_frame']),
        DeclareLaunchArgument('depth_frame', default_value=[mynteye, '_depth_frame']),
        DeclareLaunchArgument('points_frame', default_value=[mynteye, '_points_frame']),
        DeclareLaunchArgument('imu_frame', default_value=[mynteye, '_imu_frame']),
        DeclareLaunchArgument('temp_frame', default_value=[mynteye, '_temp_frame']),
        DeclareLaunchArgument('imu_frame_processed', default_value=[mynteye, '_imu_frame_processed']),
        DeclareLaunchArgument('left_mono_topic', default_value=[mynteye, '/left/image_mono']),
        DeclareLaunchArgument('left_color_topic', default_value=[mynteye, '/left/image_color']),
        DeclareLaunchArgument('right_mono_topic', default_value=[mynteye, '/right/image_mono']),
        DeclareLaunchArgument('right_color_topic', default_value=[mynteye, '/right/image_color']),
        DeclareLaunchArgument('depth_topic', default_value=[mynteye, '/depth/image_raw']),
        DeclareLaunchArgument('points_topic', default_value=[mynteye, '/points/data_raw']),
        DeclareLaunchArgument('imu_topic', default_value=[mynteye, '/imu/data_raw']),
        DeclareLaunchArgument('temp_topic', default_value=[mynteye, '/temp/data_raw']),
        DeclareLaunchArgument('imu_processed_topic', default_value=[mynteye, '/imu/data_raw_processed']),
        OpaqueFunction(function=_setup),
    ])
