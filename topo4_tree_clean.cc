#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/mobility-module.h"
#include "ns3/netanim-module.h"

using namespace ns3;

int main () {
    NodeContainer nodes;
    nodes.Create (15);

    InternetStackHelper internet;
    internet.Install (nodes);

    PointToPointHelper p2p;
    p2p.SetDeviceAttribute ("DataRate", StringValue ("5Mbps"));
    p2p.SetChannelAttribute ("Delay", StringValue ("2ms"));

    for (uint32_t i = 1; i < 15; i++) {
        p2p.Install (NodeContainer (nodes.Get ((i - 1) / 2), nodes.Get (i)));
    }

    MobilityHelper mobility;
    mobility.SetMobilityModel ("ns3::ConstantPositionMobilityModel");
    mobility.Install (nodes);

    AnimationInterface anim ("topo4_tree_clean.xml");

    anim.SetConstantPosition (nodes.Get (0), 50, 80);
    for (uint32_t i = 1; i < 15; i++) {
        anim.SetConstantPosition (nodes.Get (i),
                                  30 + (i % 4) * 15,
                                  60 - (i / 4) * 12);
    }

    Simulator::Run ();
    Simulator::Destroy ();
    return 0;
}
