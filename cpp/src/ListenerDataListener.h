#ifndef __LISTENER_H__
  #define __LISTENER_H__

  #include <string>
  #include <sstream>
  #include <iostream>
  #include "ccpp_dds_dcps.h" 
  #include "CheckStatus.h"
  #include "ccpp_ListenerData.h"
  using namespace ListenerData;

  // ------------------------------Topic Listener-----------lt------------------------
  class ListenerTopicListener: public virtual DDS::TopicListener
  {
	  bool Topic_Closed;

	  virtual void on_inconsistent_topic (DDS::Topic_ptr the_topic, const DDS:: InconsistentTopicStatus& status)  //��һ�µ�����
	  THROW_ORB_EXCEPTIONS;

  };
   // ------------------------------subscriber Listener-----------lt------------------------

  class ListenerSubscriberListener:public virtual DDS::SubscriberListener
  {
       bool Subscriber_Closed;
	    virtual void on_data_on_readers (DDS::Subscriber_ptr subs) 
			THROW_ORB_EXCEPTIONS;
	   virtual void on_requested_deadline_missed (DDS::DataReader_ptr reader, const DDS:: RequestedDeadlineMissedStatus& status) 
		   THROW_ORB_EXCEPTIONS;
	   virtual void on_requested_incompatible_qos (DDS:: DataReader_ptr reader, const DDS:: RequestedIncompatibleQosStatus& status)
		   THROW_ORB_EXCEPTIONS;
	   virtual void on_sample_rejected ( DDS:: DataReader_ptr reader, const DDS:: SampleRejectedStatus& status)
		   THROW_ORB_EXCEPTIONS;
	   virtual void on_liveliness_changed (DDS::DataReader_ptr reader, const DDS::LivelinessChangedStatus& status)
		   THROW_ORB_EXCEPTIONS;
	   virtual void on_data_available (DDS::DataReader_ptr reader)
		   THROW_ORB_EXCEPTIONS;
	   virtual void on_subscription_matched (DDS::DataReader_ptr reader, const DDS:: SubscriptionMatchedStatus& status)
		   THROW_ORB_EXCEPTIONS;
	   virtual void on_sample_lost (DDS::DataReader_ptr reader, const DDS:: SampleLostStatus& status)
		   THROW_ORB_EXCEPTIONS;

  };
 // ------------------------------DataWriter Listeners ------lt------------------------
  class ListenerDataWriterListener:public virtual DDS::DataWriterListener
  {
	  bool DataWriter_Closed; 
	  MsgDataWriter_var m_MsgWriter;   
	  DDS::GuardCondition_var m_DataWriter_guardCond;   
	  virtual void on_offered_deadline_missed (DDS::DataWriter_ptr writer, const DDS::OfferedDeadlineMissedStatus& status)
		  THROW_ORB_EXCEPTIONS;
	  virtual void on_offered_incompatible_qos (DDS::DataWriter_ptr writer, const DDS:: OfferedIncompatibleQosStatus& status)
		  THROW_ORB_EXCEPTIONS;
	  virtual void on_liveliness_lost (DDS::DataWriter_ptr writer, const DDS:: LivelinessLostStatus& status)
		  THROW_ORB_EXCEPTIONS;
	  virtual void on_publication_matched (DDS::DataWriter_ptr writer, const DDS::PublicationMatchedStatus& status)  
		  THROW_ORB_EXCEPTIONS;
  };
  // ------------------------------DataReader Listeners ------------------------------
  class ListenerDataListener: public virtual DDS::DataReaderListener
  {

    public:

      bool m_closed; 
      MsgDataReader_var m_MsgReader;
      DDS::GuardCondition_var m_guardCond; 

	  ListenerDataListener () {
		  m_guardCond = new DDS::GuardCondition();
		  m_closed = false;
	  }

      /* Callback method implementation. */
      virtual void on_data_available(DDS::DataReader_ptr reader)   
        THROW_ORB_EXCEPTIONS;

      virtual void on_requested_deadline_missed(DDS::DataReader_ptr reader,
        const DDS::RequestedDeadlineMissedStatus &status)THROW_ORB_EXCEPTIONS;

      virtual void on_requested_incompatible_qos(DDS::DataReader_ptr reader,
        const DDS::RequestedIncompatibleQosStatus &status)THROW_ORB_EXCEPTIONS;

      virtual void on_sample_rejected(DDS::DataReader_ptr reader, const DDS
        ::SampleRejectedStatus &status)THROW_ORB_EXCEPTIONS;

      virtual void on_liveliness_changed(DDS::DataReader_ptr reader, const DDS
        ::LivelinessChangedStatus &status)THROW_ORB_EXCEPTIONS;

      virtual void on_subscription_matched(DDS::DataReader_ptr reader, const
        DDS::SubscriptionMatchedStatus &status)THROW_ORB_EXCEPTIONS;

      virtual void on_sample_lost(DDS::DataReader_ptr reader, const DDS
        ::SampleLostStatus &status)THROW_ORB_EXCEPTIONS;
  };




#endif
