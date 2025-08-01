#include <string>
#include <iostream>
#include "DDSEntityManager.h"
#include "ccpp_ListenerData.h"
#include "ListenerDataListener.h"
#include "os.h"

using namespace DDS;
using namespace ListenerData;

int main (int argc, char *argv[])
{
  MsgSeq msgList;
  SampleInfoSeq infoSeq;
  Duration_t timeout = { 0, 200000000 };
  int count = 0;
  DDSEntityManager mgr;

  char partition_name[] = "Listener example";
  mgr.createParticipant(partition_name);

  MsgTypeSupport_var st = new MsgTypeSupport();
  mgr.registerType(st.in());

  char topic_name[] = "ListenerData_Msg";
  mgr.createTopic(topic_name);
  mgr.createSubscriber();
  mgr.createReader();

  DataReader_var dreader = mgr.getReader();
  ListenerDataListener * myListener = new ListenerDataListener();
  myListener->m_MsgReader = MsgDataReader::_narrow(dreader.in());
  checkHandle(myListener->m_MsgReader.in(), "MsgDataReader::_narrow");

  cout << "=== [ListenerDataSubscriber] set_listener" << endl;

  DDS::StatusMask mask = DATA_AVAILABLE_STATUS;
  myListener->m_MsgReader->set_listener(myListener, mask);
  cout << "=== [ListenerDataSubscriber] Ready ..." << endl;
  myListener->m_closed = false;

  DDS::WaitSet_var ws = new DDS::WaitSet();
  ws->attach_condition(myListener->m_guardCond);
  DDS::ConditionSeq condSeq;

  os_sleep(5000000000000);
  cout << "===[ListenerDataSubscriber] Market Closed" << endl;
  //cleanup
  mgr.deleteReader(myListener->m_MsgReader.in ());
  mgr.deleteSubscriber();
  mgr.deleteTopic();
  mgr.deleteParticipant();
  delete myListener;
  cout << "Completed Listener example." << endl;
  
  return 0;
}
