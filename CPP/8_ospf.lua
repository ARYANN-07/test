R1 configuration
enable
configure terminal

router ospf 1
network 192.168.1.0 0.0.0.255 area 0
network 10.0.12.0 0.0.0.3 area 0

end
write memory


R2 configuration
enable
configure terminal

router ospf 1
network 192.168.2.0 0.0.0.255 area 0
network 10.0.12.0 0.0.0.3 area 0
network 10.0.23.0 0.0.0.3 area 0

end
write memory


R3 configuration
enable
configure terminal

router ospf 1
network 192.168.3.0 0.0.0.255 area 0
network 10.0.23.0 0.0.0.3 area 0

end
write memory


These OSPF commands assume the interface IP addresses have already been configured and enabled.
4. Verification commands
show ip ospf neighbor
show ip route
show ip protocols
show ip interface brief