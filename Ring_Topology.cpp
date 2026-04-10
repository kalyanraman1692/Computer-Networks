#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/mobility-module.h"
#include "ns3/netanim-module.h"
using namespace ns3;
int main ()
{
 NodeContainer nodes;
 nodes.Create (16);
 InternetStackHelper internet;
 internet.Install (nodes);
 PointToPointHelper p2p;
 p2p.SetDeviceAttribute ("DataRate", StringValue
("5Mbps"));
 p2p.SetChannelAttribute ("Delay", StringValue ("2ms"));
 for (uint32_t i = 0; i < nodes.GetN (); i++)
 p2p.Install (NodeContainer (nodes.Get (i), nodes.Get ((i
+ 1) % nodes.GetN ())));
 MobilityHelper mobility;
 mobility.SetMobilityModel
("ns3::ConstantPositionMobilityModel");
 mobility.Install (nodes);
 AnimationInterface anim ("ring.xml");
 for (uint32_t i = 0; i < nodes.GetN (); i++)
 anim.SetConstantPosition (
 nodes.Get (i),
 50 + 30 * cos (2 * M_PI * i / nodes.GetN ()),
 50 + 30 * sin (2 * M_PI * i / nodes.GetN ())
 );
 Simulator::Run ();
 Simulator::Destroy ();
 return 0;
}
