
#include "DDSEntityManager.h"
#include "ListenerDataListener.h"

void DDSEntityManager::createParticipant(const char *partitiontName)
{
	//说明你要加入的是那个域
  domain = DOMAIN_ID_DEFAULT;
  //创建实体，相当于有一个管道
  dpf = DomainParticipantFactory::get_instance();
  //检查管道的是否创建成功
  checkHandle(dpf.in(), "DDS::DomainParticipantFactory::get_instance");
  /*
  创建域参与者的实体并且设置其（要加入的域，QOS，监听器，应用程序感兴趣的状态）
  (DDS::DomainId_t domainId, const DomainParticipantQos& qos, DomainParticipantListener_ptr a_listener, StatusMask mask）
  */
  participant = dpf->create_participant(domain, PARTICIPANT_QOS_DEFAULT, NULL,
    STATUS_MASK_NONE);
  //检查域参与者的是否创建成功
  checkHandle(participant.in(),
    "DDS::DomainParticipantFactory::create_participant");
  //应用程序名
  partition = partitiontName;
}

void DDSEntityManager::deleteParticipant()
{
   status = dpf->delete_participant(participant.in());
   checkStatus(status, "DDS::DomainParticipantFactory::delete_participant");
}

void DDSEntityManager::registerType(TypeSupport *ts)
{
  typeName = ts->get_type_name();
  status = ts->register_type(participant.in(), typeName);
  checkStatus(status, "register_type");
}

void DDSEntityManager::createTopic(char *topicName)
{
	//得到域参与者默认的qos
  status = participant->get_default_topic_qos(reliable_topic_qos);
    //检查状态是否正常
  checkStatus(status, "DDS::DomainParticipant::get_default_topic_qos");
  //数据的可靠性,持久性（QOS）
  reliable_topic_qos.reliability.kind = BEST_EFFORT_RELIABILITY_QOS;
  reliable_topic_qos.durability.kind = TRANSIENT_DURABILITY_QOS;
  // DeadlineQoSPolicy : period used to trigger the listener
  // (on_requested_deadline_missed)\
  //发送端发送数据时间的限定
  reliable_topic_qos.deadline.period.nanosec = 0;
  reliable_topic_qos.deadline.period.sec = 1;
  /* Make the tailored QoS the new default.将定制的QoS设置为新的默认值 */
  status = participant->set_default_topic_qos(reliable_topic_qos);
  checkStatus(status, "DDS::DomainParticipant::set_default_topic_qos");
    //ListenerTopicListener * myTopicListener = new ListenerTopicListener;
  /* Use the changed policy when defining the ListenerData topic */
  topic = participant->create_topic(topicName, typeName, reliable_topic_qos,
    NULL, STATUS_MASK_NONE);
  checkHandle(topic.in(), "DDS::DomainParticipant::create_topic ()");
}

void DDSEntityManager::deleteTopic()
{
  status = participant->delete_topic(topic);
  checkStatus(status, "DDS.DomainParticipant.delete_topic");
}

void DDSEntityManager::createPublisher()
{
	//得到域参与者为发布者设定的默认的qos
  status = participant->get_default_publisher_qos(pub_qos);
  checkStatus(status, "DDS::DomainParticipant::get_default_publisher_qos");
  //将域参与者的名字加入的发布者列表
  pub_qos.partition.name.length(1);
  pub_qos.partition.name[0] = partition;
  //创建域参与者发布者实体
  publisher = participant->create_publisher(pub_qos, NULL, STATUS_MASK_NONE);
  checkHandle(publisher.in(), "DDS::DomainParticipant::create_publisher");
}

void DDSEntityManager::deletePublisher()
{
  participant->delete_publisher(publisher);
}

void DDSEntityManager::createWriter()
{
    DataWriterQos dw_qos;
    status = publisher->get_default_datawriter_qos(dw_qos);
    checkStatus(status, "DDS::DomainParticipant::get_default_publisher_qos");
    status = publisher->copy_from_topic_qos(dw_qos, reliable_topic_qos);
    checkStatus(status, "DDS::Publisher::copy_from_topic_qos");
    dw_qos.writer_data_lifecycle.autodispose_unregistered_instances = false;
    writer = publisher->create_datawriter(topic.in(),
        dw_qos, NULL,STATUS_MASK_NONE);
    checkHandle(writer, "DDS::Publisher::create_datawriter (chatMessage)");
}

void DDSEntityManager::deleteWriter(DDS::DataWriter_ptr dataWriter)
{
   status = publisher->delete_datawriter(dataWriter);
   checkStatus(status, "DDS::Publisher::delete_datawriter ");
}

void DDSEntityManager::createSubscriber()
{
  status = participant->get_default_subscriber_qos(sub_qos);
  checkStatus(status, "DDS::DomainParticipant::get_default_subscriber_qos");
  sub_qos.partition.name.length(1);
  sub_qos.partition.name[0] = partition;
  
  ListenerSubscriberListener * mysub = new ListenerSubscriberListener;
  subscriber = participant->create_subscriber(sub_qos,NULL,STATUS_MASK_NONE);
  checkHandle(subscriber.in(), "DDS::DomainParticipant::create_subscriber");
}

void DDSEntityManager::deleteSubscriber()
{
  participant->delete_subscriber(subscriber);
}

void DDSEntityManager::createReader()
{
  status = subscriber->get_default_datareader_qos(dr_qos);
  checkStatus(status, "DDS::Subscriber::get_default_datareader_qos");
  status = subscriber->copy_from_topic_qos(dr_qos, reliable_topic_qos);
  checkStatus(status, "DDS::Subscriber::copy_from_topic_qos");
  // DeadlineQoSPolicy : period used to trigger
  dr_qos.deadline.period.nanosec = 0;
  dr_qos.deadline.period.sec =3;
  dr_qos.resource_limits.max_samples_per_instance=1;
  //设置存活性qos
  //dr_qos.liveliness.kind = MANUAL_BY_TOPIC_LIVELINESS_QOS;
  reader = subscriber->create_datareader(topic.in(),
  dr_qos, NULL, STATUS_MASK_NONE);
  checkHandle(reader, "DDS::Subscriber::create_datareader ()");
}

void DDSEntityManager::deleteReader(DDS::DataReader_ptr dataReader)
{
   status = subscriber->delete_datareader(dataReader);
   checkStatus(status, "DDS::Subscriber::delete_datareader ");
}

DataReader_ptr DDSEntityManager::getReader()
{
  return DataReader::_duplicate(reader.in());
}

DataWriter_ptr DDSEntityManager::getWriter()
{
  return DataWriter::_duplicate(writer.in());
}

Publisher_ptr DDSEntityManager::getPublisher()
{
  return Publisher::_duplicate(publisher.in());
}

Subscriber_ptr DDSEntityManager::getSubscriber()
{
  return Subscriber::_duplicate(subscriber.in());
}

Topic_ptr DDSEntityManager::getTopic()
{
  return Topic::_duplicate(topic.in());
}

DomainParticipant_ptr DDSEntityManager::getParticipant()
{
  return DomainParticipant::_duplicate(participant.in());
}

DDSEntityManager::~DDSEntityManager(){

}
