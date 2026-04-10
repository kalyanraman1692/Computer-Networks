#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/mobility-module.h"
#include "ns3/netanim-module.h"
using namespace ns3;
int main ()
{
 NodeContainer hub;
 hub.Create (1);
 NodeContainer nodes;
 nodes.Create (14);
 InternetStackHelper internet;
 internet.Install (hub);
 internet.Install (nodes);
 PointToPointHelper p2p;
 p2p.SetDeviceAttribute ("DataRate", StringValue
("5Mbps"));
 p2p.SetChannelAttribute ("Delay", StringValue ("2ms"));
 for (uint32_t i = 0; i < nodes.GetN (); i++)
 p2p.Install (NodeContainer (hub.Get (0), nodes.Get (i)));
 MobilityHelper mobility;
 mobility.SetMobilityModel
("ns3::ConstantPositionMobilityModel");
 mobility.InstallAll ();
 AnimationInterface anim ("star.xml");
 anim.SetConstantPosition (hub.Get (0), 50, 50);
 for (uint32_t i = 0; i < nodes.GetN (); i++)
 anim.SetConstantPosition (nodes.Get (i), 20 + i * 4, 20);
 Simulator::Run ();
 Simulator::Destroy ();
 return 0;
}