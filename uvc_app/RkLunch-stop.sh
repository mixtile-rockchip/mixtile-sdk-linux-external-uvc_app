#!/bin/sh

rcK()
{
	for i in $(ls -r /oem/usr/etc/init.d/S??*) ;do

		# Ignore dangling symlinks (if any).
		[ ! -f "$i" ] && continue

		case "$i" in
			*.sh)
				# Source shell script for speed.
				(
					trap - INT QUIT TSTP
					set stop
					. $i
				)
				;;
			*)
				# No sh extension, so fork subprocess.
				$i stop
				;;
		esac
	done
}
echo "Stop Application ..."
killall uvc_app

cnt=0
while [ 1 ];
do
	sleep 1
	cnt=$(( cnt + 1 ))
	if [ $cnt -eq 8 ]; then
		echo "killall -9 uvc_app"
		killall -9 uvc_app
		sleep 0.1
		break
	fi
	ps|grep uvc_app|grep -v grep
	if [ $? -ne 0 ]; then
		echo "uvc_app exit"
		break
	else
		echo "uvc_app active"
	fi
done
#rcK
