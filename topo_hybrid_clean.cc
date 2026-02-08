#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/mobility-module.h"
#include "ns3/netanim-module.h"

using namespace ns3;

int main () {

    NodeContainer core;
    core.Create (1);

    NodeContainer dist;
    dist.Create (4);

    NodeContainer hosts;
    hosts.Create (16);

    InternetStackHelper internet;
    internet.Install (core);
    internet.Install (dist);
    internet.Install (hosts);

    PointToPointHelper p2p;
    p2p.SetDeviceAttribute ("DataRate", StringValue ("10Mbps"));
    p2p.SetChannelAttribute ("Delay", StringValue ("2ms"));

    // Core to Distribution
    for (uint32_t i = 0; i < 4; i++) {
        NodeContainer link (core.Get (0), dist.Get (i));
        p2p.Install (link);
    }

    // Distribution to Hosts
    uint32_t h = 0;
    for (uint32_t i = 0; i < 4; i++) {
        for (uint32_t j = 0; j < 4; j++) {
            NodeContainer link (dist.Get (i), hosts.Get (h));
            p2p.Install (link);
            h++;
        }
    }

    MobilityHelper mobility;
    mobility.SetMobilityModel ("ns3::ConstantPositionMobilityModel");
    mobility.Install (core);
    mobility.Install (dist);
    mobility.Install (hosts);

    AnimationInterface anim ("topo_hybrid_clean.xml");

    // Core (top)
    anim.SetConstantPosition (core.Get (0), 50, 80);

    // Distribution (middle)
    anim.SetConstantPosition (dist.Get (0), 20, 55);
    anim.SetConstantPosition (dist.Get (1), 40, 55);
    anim.SetConstantPosition (dist.Get (2), 60, 55);
    anim.SetConstantPosition (dist.Get (3), 80, 55);

    // Hosts (bottom, grouped)
    h = 0;
    for (uint32_t i = 0; i < 4; i++) {
        for (uint32_t j = 0; j < 4; j++) {
            anim.SetConstantPosition (
                hosts.Get (h),
                15 + i * 20,
                35 - j * 7
            );
            h++;
        }
    }

    Simulator::Stop (Seconds (10));
    Simulator::Run ();
    Simulator::Destroy ();

    return 0;
}
