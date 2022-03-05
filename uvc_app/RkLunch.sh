#!/bin/sh

start_app()
{
  rm /etc/init.d/S50usb* -rf
  echo "##### insmod ko ..."
  /oem/usr/ko/insmod_ko.sh
  echo "##### start uvc_app ..."
  /oem/usr/bin/usb_config.sh
  #/oem/usr/bin/uvc_app 640 480 &
  ifconfig lo 127.0.0.1
  /oem/usr/bin/rk_mpi_uvc
}

ulimit -c unlimited
echo "/data/core-%p-%e" > /proc/sys/kernel/core_pattern

# cpu
# echo performance > /sys/devices/system/cpu/cpufreq/policy0/scaling_governor
# echo userspce > /sys/devices/system/cpu/cpufreq/policy4/scaling_governor
# echo 1896000 > /sys/devices/system/cpu/cpufreq/policy4/scaling_setspeed
# echo userspce > /sys/devices/system/cpu/cpufreq/policy6/scaling_governor
# echo 1896000 > /sys/devices/system/cpu/cpufreq/policy6/scaling_setspeed

start_app
