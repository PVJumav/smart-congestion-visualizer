## README Innovation Section
This project simplifies complex enterprise-grade congestion analytics into a lightweight, real-time C++ terminal tool that can run even on embedded Linux routers or IoT devices. The project offers an accessible way to monitor and visualize packet congestion levels without expensive infrastructure, unlocking possibilities for small ISPs, smart home networks, and educational labs.


[Start]
   |
   v
[Initialize Raw Socket / libpcap]
   |
   v
[Capture Packet]
   |
   v
[Parse Headers (Ethernet/IP/TCP)]
   |
   v
[Extract Fields (IPs, Ports, Flags)]
   |
   v
[Update Packet Statistics]
   |
   v
[Every 1s -> Evaluate Congestion Level]
   |
   v
[Display Congestion Status]
   |
   v
[Log Results (Optional)]
   |
   v
[Repeat]
