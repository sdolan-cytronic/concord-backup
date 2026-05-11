from setuptools import find_packages
from setuptools import setup

setup(
    name='cypick_msgs',
    version='0.1.0',
    packages=find_packages(
        include=('cypick_msgs', 'cypick_msgs.*')),
)
