#ifndef _DDSENTITYMGR_
  #define _DDSENTITYMGR_


  #include "ccpp_dds_dcps.h"
  #include "CheckStatus.h"
  using namespace DDS;

  class DDSEntityManager
  {

      /* Generic DDS entities 一般的DDS实体*/
      DomainParticipantFactory_var dpf;    //参与者智能指针
      DomainParticipant_var participant;  //域的参与者
      Topic_var topic;  //主题
      Publisher_var publisher;  //数据发布者
      Subscriber_var subscriber; //数据发送者
      DataWriter_var writer;    //数据写着
      DataReader_var reader;    //数据读者

      /* QosPolicy holders 服务质量所有者*/
      TopicQos reliable_topic_qos;    //可靠的主题qos
      TopicQos setting_topic_qos;   //设置的主题qos
      PublisherQos pub_qos;        //发布者qos
      SubscriberQos sub_qos;		 //订阅者qos
      DataReaderQos dr_qos;          //读数据qos

      DomainId_t domain;        //域
      ReturnCode_t status;      //状态

      DDS::String_var partition;//区分名字
      DDS::String_var typeName;
    public:
      void createParticipant(const char *partitiontName);
      void deleteParticipant();
      void registerType(TypeSupport *ts);
      void createTopic(char *topicName);
      void deleteTopic();
      void createPublisher();
      void deletePublisher();
      void createWriter();
      void deleteWriter(DDS::DataWriter_ptr dataWriter);
      void createSubscriber();
      void deleteSubscriber();
      void createReader();
      void deleteReader(DDS::DataReader_ptr dataReader);
      DataReader_ptr getReader();
      DataWriter_ptr getWriter();
      Publisher_ptr getPublisher();
      Subscriber_ptr getSubscriber();
      Topic_ptr getTopic();
      DomainParticipant_ptr getParticipant();
      ~DDSEntityManager();
  };

#endif
