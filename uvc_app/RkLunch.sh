#!/bin/sh
post_chk()
{
	#TODO: ensure /userdata mount done
	cnt=0
	while [ $cnt -lt 30 ];
	do
		cnt=$(( cnt + 1 ))
		if mount | grep -w userdata; then
			break
		fi
		sleep .1
	done

	# if ko exist, install ko first
	default_ko_dir=/ko
	if [ -f "/oem/usr/ko/insmod_ko.sh" ];then
		default_ko_dir=/oem/usr/ko
	fi
	if [ -f "$default_ko_dir/insmod_ko.sh" ];then
		cd $default_ko_dir && sh insmod_ko.sh && cd -
	fi

        ifconfig lo 127.0.0.1

	# if /data/rkuvc not exist, cp /usr/share
	rkuvc_ini=/userdata/rkuvc.ini
	default_rkuvc_ini=/usr/share/rkuvc.ini
	if [ ! -f "$default_rkuvc_ini" ];then
		default_rkuvc_ini=/oem/usr/share/rkuvc.ini
	fi
	if [ ! -f "$default_rkuvc_ini" ];then
		echo "Error: not found rkuvc.ini !!!"
		exit -1
	fi
	if [ ! -f "$rkuvc_ini" ]; then
		cp $default_rkuvc_ini $rkuvc_ini -f
	fi
	export rk_mpi_uvc_log_level=2
	export rt_log_level=3
	if [ -d "/oem/usr/share/iqfiles" ];then
		rk_mpi_uvc -a /oem/usr/share/iqfiles &
	else
		rk_mpi_uvc &
	fi
        /oem/usr/bin/uac_app &
}
start_app()
{
  rm /etc/init.d/S50usb* -rf
  echo "##### start uvc app ..."
  /oem/usr/bin/usb_config.sh uac1
  post_chk &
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
