#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/csma-module.h"
#include "ns3/mobility-module.h"
#include "ns3/netanim-module.h"
using namespace ns3;
int main ()
{
 NodeContainer starHub;
 starHub.Create (1);
 NodeContainer starNodes;
 starNodes.Create (6);
 NodeContainer busNodes;
 busNodes.Create (6);
 NodeContainer ringNodes;
 ringNodes.Create (7);
 InternetStackHelper internet;
 internet.Install (starHub);
 internet.Install (starNodes);
 internet.Install (busNodes);
 internet.Install (ringNodes);
 PointToPointHelper p2p;
 p2p.SetDeviceAttribute ("DataRate", StringValue
("5Mbps"));
 p2p.SetChannelAttribute ("Delay", StringValue ("2ms"));
 for (uint32_t i = 0; i < starNodes.GetN (); i++)
 p2p.Install (NodeContainer (starHub.Get (0),
starNodes.Get (i)));
 CsmaHelper csma;
 csma.SetChannelAttribute ("DataRate", StringValue
("100Mbps"));
 csma.SetChannelAttribute ("Delay", StringValue ("1ms"));
 csma.Install (busNodes);
 for (uint32_t i = 0; i < ringNodes.GetN (); i++)
 p2p.Install (NodeContainer (ringNodes.Get (i),
ringNodes.Get ((i + 1) % ringNodes.GetN ())));
 MobilityHelper mobility;
 mobility.SetMobilityModel
("ns3::ConstantPositionMobilityModel");
 mobility.InstallAll ();
 AnimationInterface anim ("hybrid.xml");
 anim.SetConstantPosition (starHub.Get (0), 30, 60);
 for (uint32_t i = 0; i < starNodes.GetN (); i++)
 anim.SetConstantPosition (starNodes.Get (i), 20 + i * 5,
40);
 for (uint32_t i = 0; i < busNodes.GetN (); i++)
 anim.SetConstantPosition (busNodes.Get (i), 20 + i * 5,
20);
 for (uint32_t i = 0; i < ringNodes.GetN (); i++)
 anim.SetConstantPosition (
 ringNodes.Get (i),
 70 + 10 * cos (2 * M_PI * i / ringNodes.GetN ()),
 40 + 10 * sin (2 * M_PI * i / ringNodes.GetN ())
 );
 Simulator::Run ();
 Simulator::Destroy ();
 return 0;
}