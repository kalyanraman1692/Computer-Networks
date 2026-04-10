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
("10Mbps"));
 p2p.SetChannelAttribute ("Delay", StringValue
("2ms"));
 for (uint32_t i = 0; i < nodes.GetN (); i++)
 for (uint32_t j = i + 1; j < nodes.GetN (); j++)
 p2p.Install (NodeContainer (nodes.Get (i),
nodes.Get (j)));
 MobilityHelper mobility;
 mobility.SetMobilityModel
("ns3::ConstantPositionMobilityModel");
 mobility.Install (nodes);
 AnimationInterface anim ("mesh.xml");
 for (uint32_t i = 0; i < nodes.GetN (); i++)
 anim.SetConstantPosition (nodes.Get (i), 20 + (i %
4) * 15, 20 + (i / 4) * 15);
 Simulator::Run ();
 Simulator::Destroy ();
 return 0;
}
