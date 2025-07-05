#!/bin/bash

# configuration script for JGuardian SD Card
#echo "My first name is $1"
#echo "My surname is $2"
#echo "Total number of arguments is $#" 

echo "COPY 52-static.network" 
sudo cp 52-static.network /media/cristian/rootfs/etc/systemd/network/
echo "CREATE DIR /home/fisitron" 
sudo mkdir /media/cristian/rootfs/home/fisitron
echo "CREATE DIR /home/fisitron/JGuardian2p0" 
sudo mkdir /media/cristian/rootfs/home/fisitron/JGuardian2p0
echo "CREATE DIR /home/fisitron/JGuardian2p0/LIB" 
sudo mkdir /media/cristian/rootfs/home/fisitron/JGuardian2p0/LIB
echo "CREATE DIR /home/fisitron/JGuardian2p0/bin" 
sudo mkdir /media/cristian/rootfs/home/fisitron/JGuardian2p0/bin
echo "COPY JGuardian2p0.service" 
sudo cp JGuardian2p0.service /media/cristian/rootfs/etc/systemd/system
echo "COPY JGuardian2p0.sh" 
sudo cp JGuardian2p0.sh /media/cristian/rootfs/home/fisitron/JGuardian2p0/
echo "COPY DIR LIB" 
sudo cp -r LIB /media/cristian/rootfs/home/fisitron/JGuardian2p0/
echo "COPY JGuardian2p0 binary EXE" 
sudo cp /home/cristian/PROGETTI/GEI/JGuardian2p0_Centralina/bin/JGuardian2p0 /media/cristian/rootfs/home/fisitron/JGuardian2p0/bin
