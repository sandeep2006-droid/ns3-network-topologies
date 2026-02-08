#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/mobility-module.h"
#include "ns3/netanim-module.h"
#include <cmath>

using namespace ns3;

int main () {
    NodeContainer nodes;
    nodes.Create (16);

    InternetStackHelper internet;
    internet.Install (nodes);

    PointToPointHelper p2p;
    p2p.SetDeviceAttribute ("DataRate", StringValue ("5Mbps"));
    p2p.SetChannelAttribute ("Delay", StringValue ("2ms"));

    for (uint32_t i = 0; i < 16; i++) {
        p2p.Install (NodeContainer (nodes.Get (i),
                                    nodes.Get ((i + 1) % 16)));
    }

    MobilityHelper mobility;
    mobility.SetMobilityModel ("ns3::ConstantPositionMobilityModel");
    mobility.Install (nodes);

    AnimationInterface anim ("topo5_ring_clean.xml");

    for (uint32_t i = 0; i < 16; i++) {
        double a = 2 * M_PI * i / 16;
        anim.SetConstantPosition (nodes.Get (i),
                                  50 + 25 * cos (a),
                                  50 + 25 * sin (a));
    }

    Simulator::Run ();
    Simulator::Destroy ();
    return 0;
}
