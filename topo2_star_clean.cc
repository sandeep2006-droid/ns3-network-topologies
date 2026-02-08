#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/mobility-module.h"
#include "ns3/netanim-module.h"
#include <cmath>

using namespace ns3;

int main () {
    NodeContainer hub;
    hub.Create (1);
    NodeContainer spokes;
    spokes.Create (15);

    InternetStackHelper internet;
    internet.Install (hub);
    internet.Install (spokes);

    PointToPointHelper p2p;
    p2p.SetDeviceAttribute ("DataRate", StringValue ("5Mbps"));
    p2p.SetChannelAttribute ("Delay", StringValue ("2ms"));

    for (uint32_t i = 0; i < 15; i++) {
        p2p.Install (NodeContainer (hub.Get (0), spokes.Get (i)));
    }

    MobilityHelper mobility;
    mobility.SetMobilityModel ("ns3::ConstantPositionMobilityModel");
    mobility.Install (hub);
    mobility.Install (spokes);

    AnimationInterface anim ("topo2_star_clean.xml");

    anim.SetConstantPosition (hub.Get (0), 50, 50);
    for (uint32_t i = 0; i < 15; i++) {
        double a = 2 * M_PI * i / 15;
        anim.SetConstantPosition (spokes.Get (i),
                                  50 + 30 * cos (a),
                                  50 + 30 * sin (a));
    }

    Simulator::Run ();
    Simulator::Destroy ();
    return 0;
}
