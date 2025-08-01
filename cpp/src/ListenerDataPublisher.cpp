#include <string>
#include <sstream>
#include <iostream>
#include "DDSEntityManager.h"
#include "ccpp_ListenerData.h"
#include "os.h"


using namespace DDS;
using namespace ListenerData;


int main (int argc, char *argv[])
{
  os_time delay_2s = { 1, 10000 };
  DDSEntityManager mgr;

  // create domain participant
  char partition_name[] = "Listener example";
  mgr.createParticipant(partition_name);

  //create type
  MsgTypeSupport_var mt = new MsgTypeSupport();
  mgr.registerType(mt.in());

  //create Topic
  char topic_name[] = "ListenerData_Msg";
  mgr.createTopic(topic_name);

  //create Publisher
  mgr.createPublisher();

  // create DataWriter
  mgr.createWriter();

  // Publish Events
  DataWriter_var dwriter = mgr.getWriter(); 
  MsgDataWriter_var listenerWriter = MsgDataWriter::_narrow(dwriter.in());


  Msg msgInstance;
  msgInstance.userID = 1;
  
  for (int i=0;i<5000;i++)
  {  
	  msgInstance.seq = i;
	  std::string messageStr = "HelloWorld" + std::to_string(i);
    msgInstance.message = DDS::string_dup(messageStr.c_str());
	  cout << "=== [ListenerDataPublisher] send message" << endl;
	  cout << "    userID  : " << msgInstance.userID << "    seq : " <<msgInstance.seq << "    Message : \"" << msgInstance.message << "\"" << endl;
	  ReturnCode_t status = listenerWriter->write(msgInstance, HANDLE_NIL);
	  checkStatus(status, "MsgDataWriter::write");
	  os_nanoSleep(delay_2s);

	  DDS::string_free(msgInstance.message);
  }
  /* Remove the DataWriters */
  
  mgr.deleteWriter(listenerWriter.in ());

  /* Remove the Publisher. */
  mgr.deletePublisher();

  /* Remove the Topics. */
  mgr.deleteTopic();

  /* Remove Participant. */
  mgr.deleteParticipant();
 
  return 0;
}
