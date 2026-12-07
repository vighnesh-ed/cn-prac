@echo off
REM Runs the practical-2A commands and saves everything to commands_output.txt (then screenshot / copy from it)
set OUT=commands_output.txt
echo ===== ping ===== > %OUT%
ping -n 4 127.0.0.1 >> %OUT%
echo ===== ipconfig /all ===== >> %OUT%
ipconfig /all >> %OUT%
echo ===== arp -a ===== >> %OUT%
arp -a >> %OUT%
echo ===== netstat -an ===== >> %OUT%
netstat -an >> %OUT%
echo ===== nbtstat -n ===== >> %OUT%
nbtstat -n >> %OUT%
echo ===== nslookup ===== >> %OUT%
nslookup example.com >> %OUT%
echo ===== route print ===== >> %OUT%
route print >> %OUT%
echo ===== tracert ===== >> %OUT%
tracert -d -h 8 8.8.8.8 >> %OUT%
echo Done - see %OUT%
pause
