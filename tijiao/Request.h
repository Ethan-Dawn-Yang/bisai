#pragma once
#include "def.h"


class Request
{
public:

    Request(vector<Disk> disk);

    ~Request();

    void timestamp_action(int t);

    void delete_action();

    void write_action();

    void read_action(int G, int V);

    int readUpdate(Disk& aDisk, int aDiskIndex, std::map<int, std::list<ReadRequest*>>::iterator& it);
private:
    //返回请求完成列表
    vector<int> schedule_actions(int G, int V);


    //跳转位置
    void jumpPos(Disk & aDisk,int aPos);
    //移动N个位置
    void pass(Disk& aDisk,  int& aG, int aCount);
    //读取一个
    int readOne(Disk& aDisk,int& aG, std::map<int, std::list<ReadRequest*>>::iterator& it);

    //获取底盘第一个请求的存储位置
    int diskFirstReqPos(Disk& aDisk, std::set<int> & aJumpedReq,  int& aReqNum);

    int object_id;
    int prev_id;
    bool is_done;
    vector<Disk> m_disk;
    map<int, Object> m_objects;             // 所有对象
    map<int, std::list<ReadRequest*>> m_objReqMap;             // 对象到请求的映射表
    std::list<ReadRequest> m_active_reqs;  // 活跃的读取请求
};