from setuptools import find_packages, setup

package_name = "audio_recorder"

setup(
    name=package_name,
    version="0.0.0",
    packages=find_packages(exclude=["test"]),
    data_files=[
        ("share/ament_index/resource_index/packages", ["resource/" + package_name]),
        ("share/" + package_name, ["package.xml"]),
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
            "record_audiosender = audio_recorder.record_audiosender:main",
            "go2_speaker = audio_recorder.go2_speaker:main",
            "go2_denoise_asr = audio_recorder.go2_denoise_asr:main",
        ],
    },
)
