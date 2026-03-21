from setuptools import find_packages, setup
from glob import glob

package_name = "go2_tutorial_py"

setup(
    name=package_name,
    version="0.0.0",
    packages=find_packages(exclude=["test"]),
    data_files=[
        ("share/ament_index/resource_index/packages", ["resource/" + package_name]),
        ("share/" + package_name, ["package.xml"]),
        ("share/" + package_name + "/launch", glob("launch/*.launch.py")),
        ("share/" + package_name + "/params", glob("params/*params.yaml")),
    ],
    install_requires=["setuptools"],
    zip_safe=True,
    maintainer="wizard",
    maintainer_email="minghaodong92@gmail.com",
    description="TODO: Package description",
    license="TODO: License declaration",
    extras_require={
        "test": [
            "pytest",
        ],
    },
    entry_points={
        "console_scripts": [
            "go2_ctrl_py = go2_tutorial_py.go2_ctrl_py:main",
            "go2_state_py = go2_tutorial_py.go2_state_py:main",
            "go2_cruising_server_py = go2_tutorial_py.go2_cruising_server_py:main",
            "go2_cruising_client_py = go2_tutorial_py.go2_cruising_client_py:main",
            "go2_nav_server_py = go2_tutorial_py.go2_nav_server_py:main",
            "go2_nav_client_py = go2_tutorial_py.go2_nav_client_py:main",
        ],
    },
)
