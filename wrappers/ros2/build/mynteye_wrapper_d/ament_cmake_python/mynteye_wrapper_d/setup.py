from setuptools import find_packages
from setuptools import setup

setup(
    name='mynteye_wrapper_d',
    version='1.0.0',
    packages=find_packages(
        include=('mynteye_wrapper_d', 'mynteye_wrapper_d.*')),
)
