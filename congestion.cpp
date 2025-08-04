#include <pcap.h>
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <ctime>
#include <thread>
#include <atomic>
#include <mutex>

#pragma comment(lib, "wpcap.lib")
#pragma comment(lib, "ws2_32.lib")

using namespace std;

atomic<int> total_packets(0);
atomic<int> syn_count(0);
atomic<int> ack_count(0);
mutex cout_mutex;

void evaluate_congestion() {
    while (true) {
        this_thread::sleep_for(chrono::seconds(1));

        int packets = total_packets.exchange(0);
        int syns = syn_count.exchange(0);
        int acks = ack_count.exchange(0);

        string level;
        double syn_ack_ratio = packets > 0 ? (syns + acks) / static_cast<double>(packets) : 0;

        if (packets == 0) {
            level = "LOW"; // no traffic
        } else if (syn_ack_ratio > 0.7) {
            level = "HIGH";
        } else if (syn_ack_ratio > 0.4) {
            level = "MODERATE";
        } else {
            level = "LOW";
        }

        lock_guard<mutex> lock(cout_mutex);
        cout << "[Congestion Monitor] Packets: " << packets
             << " SYNs: " << syns
             << " ACKs: " << acks
             << " => Congestion Level: " << level << endl;
    }
}

void packet_handler(u_char* param, const struct pcap_pkthdr* header, const u_char* pkt_data) {
    const u_char* ip_header = pkt_data + 14; // Skip Ethernet header
    u_char protocol = ip_header[9];

    if (protocol == 6) { // TCP
        int ip_header_len = (ip_header[0] & 0x0F) * 4;
        const u_char* tcp_header = ip_header + ip_header_len;
        u_char flags = tcp_header[13];

        total_packets++;
        if (flags & 0x02) syn_count++; // SYN
        if (flags & 0x10) ack_count++; // ACK
    }
}

int main() {
    pcap_if_t* alldevs;
    pcap_if_t* device;
    int i = 0, interface_number;
    char errbuf[PCAP_ERRBUF_SIZE];

    // List all devices
    if (pcap_findalldevs(&alldevs, errbuf) == -1) {
        cerr << "Error finding devices: " << errbuf << endl;
        return 1;
    }

    cout << "Available interfaces:\n";
    for (device = alldevs; device; device = device->next) {
        cout << " [" << i++ << "] " << (device->description ? device->description : device->name) << endl;
    }

    cout << "Select the interface number to capture from: ";
    cin >> interface_number;

    if (interface_number < 0 || interface_number >= i) {
        cerr << "Invalid interface number.\n";
        pcap_freealldevs(alldevs);
        return 1;
    }

    // Select chosen device
    device = alldevs;
    for (i = 0; i < interface_number; i++) device = device->next;

    pcap_t* handle = pcap_open_live(device->name, 65536, 1, 1000, errbuf);
    if (handle == nullptr) {
        cerr << "Couldn't open device: " << errbuf << endl;
        pcap_freealldevs(alldevs);
        return 1;
    }

    cout << "[*] Using device: " << (device->description ? device->description : device->name) << endl;
    cout << "[*] Starting packet capture..." << endl;

    thread congestion_thread(evaluate_congestion);

    // Start packet capturing loop
    pcap_loop(handle, 0, packet_handler, nullptr);

    // Cleanup (this won't be reached unless the loop is interrupted)
    pcap_close(handle);
    pcap_freealldevs(alldevs);
    congestion_thread.join();

    return 0;
}
