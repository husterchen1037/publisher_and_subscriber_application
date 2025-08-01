#include "ListenerDataListener.h"
#include "CheckStatus.h"
#include <sstream>

using namespace DDS;
using namespace ListenerData;

// --------------------------------------------------------------------------------------------------------
//                                              ListenerDataListener                                     --
// --------------------------------------------------------------------------------------------------------

void ListenerDataListener::on_data_available(DDS::DataReader_ptr reader)
  THROW_ORB_EXCEPTIONS
{
	// os_time delay_2s = { 5, 1 };
  DDS::ReturnCode_t status;
  MsgSeq msgList;
  SampleInfoSeq infoSeq;
     //printf("---\n");
	   //status = m_MsgReader->take(msgList, infoSeq, LENGTH_UNLIMITED,
		  // ANY_SAMPLE_STATE, ANY_VIEW_STATE, ANY_INSTANCE_STATE);
	   //checkStatus(status, "MsgDataReader::read");

  status = MsgDataReader::_narrow(reader)->take(msgList, infoSeq, LENGTH_UNLIMITED,
      ANY_SAMPLE_STATE, ANY_VIEW_STATE, ANY_INSTANCE_STATE);
  checkStatus(status, "MsgDataReader::read");

           printf("=== [ListenerDataListener::on_data_available] received message\n");
	   //printf("=== [ListenerDataListener::on_data_available] - msgList.length : %d\n", msgList.length());
	   //int i=0;
	 //printf("    Message : %s\n", msgList[i].message.m_ptr);
	   
	   for (DDS::ULong j = 0; j < msgList.length(); j++)
	   {
		   //printf("\n    --- message received ---\n");
		   printf("    userID  : %d", msgList[j].userID);
		   printf("     seq    : %d", msgList[j].seq);
		   printf("    Message : %s\n", msgList[j].message.m_ptr);
		   
	   }
  status = m_MsgReader->return_loan(msgList, infoSeq);
  checkStatus(status, "MsgDataReader::return_loan");
  //unblock the waitset in Subscriber main loop���������ѭ���е�waitset����
  m_guardCond->set_trigger_value(true);
};

//����Ҫ��Ľ�ֹʱ��
void ListenerDataListener::on_requested_deadline_missed(DDS::DataReader_ptr
  reader, const DDS::RequestedDeadlineMissedStatus &status)THROW_ORB_EXCEPTIONS
{
  printf("\n=== [ListenerDataListener::on_requested_deadline_missed] : triggered\n");
  printf("\n=== [ListenerDataListener::on_requested_deadline_missed] : stopping\n");
  m_closed = true;
  // unblock the waitset in Subscriber main loop   loop���������ѭ���е�waitset����
  m_guardCond->set_trigger_value(true);
};

void ListenerDataListener::on_requested_incompatible_qos(DDS::DataReader_ptr
  reader, const DDS::RequestedIncompatibleQosStatus &status)
  THROW_ORB_EXCEPTIONS
{
  printf("\n=== [ListenerDataListener::on_requested_incompatible_qos] : triggered\n");
};


void ListenerDataListener::on_sample_rejected(DDS::DataReader_ptr reader, const
  DDS::SampleRejectedStatus &status)THROW_ORB_EXCEPTIONS
{
  printf("\n=== [ListenerDataListener::on_sample_rejected] : triggered\n");
};


void ListenerDataListener::on_liveliness_changed(DDS::DataReader_ptr reader,
  const DDS::LivelinessChangedStatus &status)THROW_ORB_EXCEPTIONS
{
  printf("\n=== [ListenerDataListener::on_liveliness_changed] : triggered\n");
};


void ListenerDataListener::on_subscription_matched(DDS::DataReader_ptr reader,
  const DDS::SubscriptionMatchedStatus &status)THROW_ORB_EXCEPTIONS
{
  printf("\n=== [ListenerDataListener::on_subscription_matched] : triggered\n");
};

void ListenerDataListener::on_sample_lost(DDS::DataReader_ptr reader, const DDS
  ::SampleLostStatus &status)THROW_ORB_EXCEPTIONS
{
  printf("\n=== [ListenerDataListener::on_sample_lost] : triggered\n");
};


// --------------------------------------------------------------------------------------------------------
//                                              ListenerDataWriterListener                              --
// --------------------------------------------------------------------------------------------------------


 void ListenerDataWriterListener::on_offered_deadline_missed (DDS::DataWriter_ptr writer, const DDS:: OfferedDeadlineMissedStatus & status)
	THROW_ORB_EXCEPTIONS
 {
       printf("\n=== [ListenerDataListener::on_offered_deadline_missed] : triggered\n");
 };
 void ListenerDataWriterListener::on_offered_incompatible_qos (DDS::DataWriter_ptr writer, const DDS:: OfferedIncompatibleQosStatus & status)
	THROW_ORB_EXCEPTIONS
 {
	  printf("\n=== [ListenerDataListener:::on_offered_incompatible_qos] : triggered\n");
	 
 };
 void ListenerDataWriterListener::on_liveliness_lost (DDS::DataWriter_ptr writer, const DDS:: LivelinessLostStatus & status)
	THROW_ORB_EXCEPTIONS
 {
	  printf("\n=== [ListenerDataListener::on_liveliness_lost] : triggered\n");

 };
 void ListenerDataWriterListener::on_publication_matched (DDS::DataWriter_ptr writer, const DDS::PublicationMatchedStatus & status)  
	THROW_ORB_EXCEPTIONS
 {
	  printf("\n=== [ListenerDataListener::on_publication_matched] : triggered\n");
 };


 // --------------------------------------------------------------------------------------------------------
 //                                              ListenerTopicListener                                   --
 // --------------------------------------------------------------------------------------------------------

	void ListenerTopicListener::on_inconsistent_topic (DDS::Topic_ptr the_topic, const DDS:: InconsistentTopicStatus& status)THROW_ORB_EXCEPTIONS
	{
		printf("\n=== [ListenerDataListener::on_inconsistent_topic] : triggered\n");
	};

	  
 // --------------------------------------------------------------------------------------------------------
 //                                              ListenerSubscriberListener                              --
 // --------------------------------------------------------------------------------------------------------
 void ListenerSubscriberListener ::on_data_on_readers (DDS::Subscriber_ptr subs) 
		THROW_ORB_EXCEPTIONS
 {
     printf("\n=== [ListenerDataListener::on_data_on_readers--] : triggered\n");
 }
 void ListenerSubscriberListener :: on_requested_deadline_missed ( DDS::DataReader_ptr reader, const DDS:: RequestedDeadlineMissedStatus& status) 
		THROW_ORB_EXCEPTIONS
	{
	    printf("\n=== [ListenerDataListener::on_requested_deadline_missed--] : triggered\n");
	}
 void  ListenerSubscriberListener :: on_requested_incompatible_qos (DDS:: DataReader_ptr reader, const DDS:: RequestedIncompatibleQosStatus& status)
		THROW_ORB_EXCEPTIONS
	{
		printf("\n=== [ListenerDataListener::on_requested_incompatible_qos--] : triggered\n");
	}
 void  ListenerSubscriberListener :: on_sample_rejected ( DDS:: DataReader_ptr reader, const DDS:: SampleRejectedStatus& status)
		THROW_ORB_EXCEPTIONS
	{
		printf("\n=== [ListenerDataListener:: on_sample_rejected--] : triggered\n");
	}
 void  ListenerSubscriberListener :: on_liveliness_changed (DDS:: DataReader_ptr reader, const DDS:: LivelinessChangedStatus& status)
		THROW_ORB_EXCEPTIONS
	{
		printf("\n=== [ListenerDataListener:: on_sample_rejected] : triggered\n");
	}
 void  ListenerSubscriberListener :: on_data_available (DDS:: DataReader_ptr reader)
		THROW_ORB_EXCEPTIONS
	{
		printf("\n=== [ListenerDataListener::on_data_available] : triggered\n");
	}
 void  ListenerSubscriberListener :: on_subscription_matched (DDS:: DataReader_ptr reader, const DDS:: SubscriptionMatchedStatus& status)
		THROW_ORB_EXCEPTIONS
	{
		printf("\n=== [ListenerDataListener::on_subscription_matched] : triggered\n");
	}
 void  ListenerSubscriberListener :: on_sample_lost ( DDS:: DataReader_ptr reader, const DDS:: SampleLostStatus& status)
		THROW_ORB_EXCEPTIONS
	{
		printf("\n=== [ListenerDataListener::on_subscription_matched] : triggered\n");
	}
