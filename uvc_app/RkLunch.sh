#!/bin/sh
rcS()
{
	for i in /oem/usr/etc/init.d/S??* ;do

		# Ignore dangling symlinks (if any).
		[ ! -f "$i" ] && continue

		case "$i" in
			*.sh)
				# Source shell script for speed.
				(
					trap - INT QUIT TSTP
					set start
					. $i
				)
				;;
			*)
				# No sh extension, so fork subprocess.
				$i start
				;;
		esac
	done
}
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
	#ifconfig eth0 up && udhcpc -i eth0 -b || ifconfig eth1 up && udhcpc -i eth1 -b
	#ifconfig wlan0 up && wpa_supplicant -B -i wlan0 -c /etc/wpa_supplicant.conf &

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

	if [ -d "/oem/usr/share/iqfiles" ];then
		rk_mpi_uvc -a /oem/usr/share/iqfiles&
	else
		rk_mpi_uvc
	fi
}
start_app()
{
  rm /etc/init.d/S50usb* -rf
  echo "##### start uvc_app ..."
  /oem/usr/bin/usb_config.sh
  ifconfig lo 127.0.0.1
  #/oem/usr/bin/uvc_app 640 480 &
}
#rcS
ulimit -c unlimited
echo "/data/core-%p-%e" > /proc/sys/kernel/core_pattern

# cpu
# echo performance > /sys/devices/system/cpu/cpufreq/policy0/scaling_governor
# echo userspce > /sys/devices/system/cpu/cpufreq/policy4/scaling_governor
# echo 1896000 > /sys/devices/system/cpu/cpufreq/policy4/scaling_setspeed
# echo userspce > /sys/devices/system/cpu/cpufreq/policy6/scaling_governor
# echo 1896000 > /sys/devices/system/cpu/cpufreq/policy6/scaling_setspeed

start_app
post_chk &
