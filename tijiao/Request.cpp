#include "Request.h"
#include <algorithm>
#include <cmath>

using namespace std;

Request::Request(vector<Disk> disk) :m_disk(disk) 
{

}

Request::~Request()
{
}

//时间片对其事件
void Request::timestamp_action(int t)
{
    string tmp;
    cin >> tmp >> tmp;
    cout << "TIMESTAMP " << t << endl;
    fflush(stdout);
}

//对象删除事件
void Request::delete_action()
{
    int delete_num = 0;//当前时间片被删除的对象个数
    list<int> aborted_reqs;//当前时间片被取消的读取请求ID

    //判题器输入
    cin >> delete_num;
    vector<int> delobj_id(delete_num);//删除的对象id
    for (int i = 0; i < delete_num; i++)
    {
        cin >> delobj_id[i];
    }

    //遍历所有被删除的对象ID
    for (auto& obj_id : delobj_id)
    {
        
        //遍历活跃请求并收集关联请求
        auto itObjReq = m_objReqMap.find(obj_id);
        if (itObjReq!= m_objReqMap.end())
        {
           
          

            for (auto& req : itObjReq->second)
            {
               

                if (req->isDone)
                {
                    continue;
                }
                req->isDel = true;
                //删除磁盘维护的读取点位图
                for (size_t i = 0; i < req->blocks_done.size(); i++)
                {
                    if (req->blocks_done[i]) continue;
                    //清除其他磁盘的读取请求
                    for (size_t ri = 0; ri < req->replicas->size(); ri++)
                    {
                        auto& replica = (*req->replicas)[ri];
                        //清除对应磁盘信息
                        auto readV = m_disk[replica.disk_index].readVec.find(replica.units[i] - 1);
                        auto itRead = readV->second.begin();
                        while (itRead != readV->second.end())
                        {
                            if ((*itRead)->req_id == req->req_id) {
                                readV->second.erase(itRead);
                                break;
                            }
                        }
                        if (readV->second.size() == 0)
                        {
                            m_disk[replica.disk_index].readVec.erase(readV);
                        }

                        m_disk[replica.disk_index].readCount--;
                    }
                }
                aborted_reqs.push_back(req->req_id);
            }
            m_objReqMap.erase(itObjReq);
        }
        else
        {
            int a = 0;
        }

        {
            auto itObj = m_objects.find(obj_id);
            //清理磁盘
            for (size_t ri = 0; ri < itObj->second.replicas.size(); ri++)
            {
                auto& replica = itObj->second.replicas[ri];
                //清除对应磁盘信息
                for (int i = 0; i < replica.units.size(); i++)
                {
                    auto itaa = m_disk[replica.disk_index].used_units.find(replica.units[i]);
                    if (itaa != m_disk[replica.disk_index].used_units.end())
                    {
                        m_disk[replica.disk_index].used_units.erase(itaa);
                    }
                    else
                    {
                        int a = 0;
                    }
                }
            }
            m_objects.erase(itObj);
        }
    }

    //输出打印
    cout << aborted_reqs.size() << endl;
    for (auto& req_id : aborted_reqs)
    {
        cout << req_id << endl;
    }

    fflush(stdout);
}

//写事件之后会更新硬盘的 id 和 已占用的存储单元
//还会更新 对象
void Request::write_action()
{
    int write_num = 0;//当前时间片要写入的对象个数
    //判题器输入
    cin >> write_num;
    vector<Object> objs(write_num);//写入的对象
    for (int i = 0; i < write_num; i++)
    {
        cin >> objs[i].id >> objs[i].size >> objs[i].tag;
    }
        
    for (int i = 0; i < objs.size(); i++)
    {
        //输出对象id
        cout << objs[i].id << endl;

        // 选择三个不同的硬盘
        vector<int> selected_disks;
        //写的副本个数
        for (int j = 0; j < REP_NUM; j++) 
        {
            // 优先选择剩余空间多的硬盘（简单策略）
            int best_disk = -1, min_used = m_disk[0].V;
            //硬盘个数
            for (int d = 0; d < m_disk.size(); d++) 
            {
                if (find(selected_disks.begin(), selected_disks.end(), d) != selected_disks.end())
                    continue;
                int used = m_disk[d].used_units.size();
                if (used < min_used)
                {
                    min_used = used;
                    best_disk = d ;//硬盘编号从1开始
                }
            }
            selected_disks.push_back(best_disk);

        }

        // 为每个副本分配存储单元
        for (int disk_index : selected_disks) //硬盘编号从1开始
        {
            //输出当前对象的对应的三个副本写入的硬盘编号
            int disk_id = disk_index + 1;
            cout << disk_id;

            ObjectReplica rep;
            rep.disk_index = disk_index;
            // 寻找连续空间（简单策略）
            if (m_disk[disk_index ].used_units.empty())
            {
                for (int b = 0; b < objs[i].size; b++)
                {
                    int save_id = 1 + b;
                    rep.units.push_back(save_id);
                    m_disk[disk_index].used_units.insert(save_id);

                    m_disk[disk_index].dataMaxPos = max(m_disk[disk_index].dataMaxPos, save_id);

                    //输出对象块写入的存储单元编号
                    cout << " " << save_id;
                }
                cout << endl;
            }
            else
            {
                int obj_id =(*m_disk[disk_index].used_units.rbegin())+1;
                if (obj_id > m_disk[disk_index].V) obj_id = 1;
                for (int b = 0; b < objs[i].size; )
                {
                    if (m_disk[disk_index].used_units.count(obj_id)==0)
                    {//无存储
                        int save_id = obj_id;
                        rep.units.push_back(save_id);
                        m_disk[disk_index].used_units.insert(save_id);
                        m_disk[disk_index].dataMaxPos = max(m_disk[disk_index].dataMaxPos, save_id);

                        //输出对象块写入的存储单元编号
                        cout << " " << save_id;
                        b++;
                    }
                    obj_id++;
                    if (obj_id > m_disk[disk_index].V) obj_id = 1;
                }
                cout << endl;
                //for (int u = 1; u <= m_disk[disk_index].used_units.size(); u++)
                //{
                //    bool ok = true;
                //    for (int k = 0; k < objs[i].size; k++)
                //    {
                //        //同一副本的对象块在同一硬盘，不同副本的对象块在不同硬盘  todo如果三个硬盘都存不下了没有处理
                //        if (m_disk[disk_index - 1].used_units.count(u + k))
                //        {
                //            ok = false;
                //            break;
                //        }
                //    }
                //    if (ok)
                //    {
                //        for (int b = 0; b < objs[i].size; b++)
                //        {
                //            rep.units.push_back(u + b);
                //            m_disk[disk_index - 1].used_units.insert(u + b);

                //            //输出对象块写入的存储单元编号
                //            cout << " " << rep.units[u + b];
                //        }
                //        cout << endl;
                //        break;
                //    }
                //}
            }
            
            objs[i].replicas.push_back(rep);
        }
        m_objects[objs[i].id] = objs[i];
    }

    fflush(stdout);
}


//todo 一个时间片内没读完的对象后边的时间片需要继续读
void Request::read_action(int G, int V)
{
    int read_num = 0;//当前时间片要读的对象个数
    //判题器输入
    cin >> read_num;
    for (int i = 0; i < read_num; ++i)
    {
        int req_id, obj_id;
        cin >> req_id >> obj_id;

        auto& obj = m_objects[obj_id];
        // 初始化请求
        ReadRequest new_req;
        new_req.req_id = req_id;
        new_req.obj_id = obj_id;
        new_req.blocks_done = vector<bool>(obj.size, false);
        new_req.replicas = &obj.replicas;
        new_req.isDel = false;
        new_req.isDone = false;
        //new_req.start_ts = current_timestamp;

        m_active_reqs.push_back( new_req);  // 存入活跃请求表

        //添加到对象请求表中
        m_objReqMap[obj_id].push_back(&m_active_reqs.back());
        //将obj信息存到点位图
         //更新位图
        for (size_t di = 0; di < obj.replicas.size(); di++)
        {
            auto& replica = obj.replicas[di];
            for (auto& obj : replica.units)
            {
                auto& readBit = m_disk[replica.disk_index].readVec[obj - 1];
                readBit.push_back(&m_active_reqs.back());
               
                m_disk[replica.disk_index].readCount++;
            }
        }

    }

    //磁头移动及令牌消耗
    vector<int> completed_req = schedule_actions(G, V);

    //上报输出打印
    //vector<int> completed_req = check_completed_requests();
    cout << completed_req.size() << endl;
    for (auto& req_id : completed_req)
    {
        cout << req_id << endl;
    }

    fflush(stdout);
}

int Request::readUpdate(Disk& aDisk, int aDiskIndex, std::map<int, std::list<ReadRequest*>>::iterator& it)
{
    auto& req = **(it->second.begin());
    int req_id =( *(it->second.begin()))->req_id;

    //更新请求信息
    //找到是对象的第几个存储单元

    int i = 0;
    for (auto& replica :* req.replicas)
    {
        if (replica.disk_index == aDiskIndex)
        {
            auto& units = replica.units;
            for (; i < units.size(); i++)
            {
                if (units[i] == it->first + 1)
                {
                    break;

                }
            }
            break;
        }
    }


    req_id = 0;
    //设置读取信息
    req.blocks_done[i] = true;
    //清除其他磁盘的读取请求

    for (size_t ri = 0; ri < req.replicas->size(); ri++)
    {
        auto& replica = (*req.replicas)[ri];
        //清除对应磁盘信息

        auto readV = m_disk[replica.disk_index].readVec.find(replica.units[i] - 1);
        auto itRead = readV->second.begin();
        while (itRead != readV->second.end())
        {
            (*itRead)->blocks_done[i] = true;
            ++itRead;



            /*if ((*itRead)->req_id == req_id) {
                readV->second.erase(itRead);
                break;
            }*/
        }
        for (auto& itreq : readV->second)
        {
            bool finished = true;
            for (int bdi = 0; bdi < itreq->blocks_done.size(); bdi++)
            {
                if (itreq->blocks_done[bdi] == false)
                {
                    finished = false;
                    break;
                }
            }
            if (finished)
            {
                itreq->isDone = true;
                req_id++;
               

            }
            m_disk[replica.disk_index].readCount--;
        }
        m_disk[replica.disk_index].readVec.erase(readV);


        /*if (readV->second.size() == 0)
        {
            m_disk[replica.disk_index].readVec.erase(readV);
        }

        m_disk[replica.disk_index].readCount--;*/
    }

    //检测该请求是否读取完成

   /* bool finished = true;
    for (int bdi = 0; bdi < req.blocks_done.size(); bdi++)
    {
        if (req.blocks_done[bdi] == false)
        {
            finished = false;
            break;
        }
    }

    if (finished)
    {
        req.isDone = true;

        return req_id;

    }
    else
    {
        return 0;
    }
    return 0;*/

    return req_id;
}


//磁头移动规划
vector<int> Request::schedule_actions(int G, int V) 
{
   
    {
        auto it = m_active_reqs.begin();
        while (it != m_active_reqs.end())
        {
            if (it->isDel == true&&it->isDone==false)
            {
                
                it = m_active_reqs.erase(it);
            }
            
            else
            {
                it++;
            }
        }
    }
    set<int> jumpedReq; //已经跳跃过的请求
    for (int d = 0; d < m_disk.size(); ++d)
    {
        Disk& disk = m_disk[d];
        if (disk.readVec.size() == 0)
        {
            std::cout << "#" << std::endl;
            continue;
        }

        //判断是否使用jump
        int V = disk.V;
        int head = disk.head_pos;
        bool useJump = true;
        int nextReadNum = 0; //磁头下一个需要读取的数据
        
        //查看探测区有无数据，没有数据则进行跳转到最早的请求上
        auto it = disk.readVec.lower_bound(disk.head_pos - 1);
        if (it != disk.readVec.end())
        {//能查找到数据
            //判断是否能够具备探测条件
            if (it->first - (disk.head_pos - 1) <= disk.preScam)
            {//探测器有数据
                nextReadNum = it->first + 1;
                useJump = false;
            }

        }
        if (disk.preScam + disk.head_pos > disk.V)
        {
            it = disk.readVec.begin();
            if (it != disk.readVec.end())
            {//能查找到数据
                //判断是否能够具备探测条件
                if (it->first < disk.preScam - (disk.V - disk.head_pos) )
                {//探测器有数据
                    nextReadNum = it->first + 1;
                    useJump = false;
                }

            }
        }
        

        if (useJump )
        {//使用跳转
            int reqNum = 0;
            int jumpNum = diskFirstReqPos(disk,jumpedReq, reqNum);
            if (jumpNum > 0)
            {//具有可以跳转的位置
                jumpPos(disk, jumpNum);
                jumpedReq.insert(reqNum);
            }
            else
            {
                std::cout << "#" << std::endl;
               
            }
            continue;
           
        }
        int dG=G;//当前磁盘的令牌数 
        //不使用跳转
        
        //移动到下一个需要读取的位置
        if (nextReadNum < disk.head_pos)
        {//环形处理
            pass(disk,dG, nextReadNum + V - disk.head_pos);
        }
        else if(nextReadNum > disk.head_pos)
        {
            pass(disk, dG, nextReadNum - disk.head_pos);
        }
        //移动磁头
        it = disk.readVec.lower_bound(disk.head_pos - 1);
        if (it== disk.readVec.end())
        {
            it = disk.readVec.begin();
        }
        disk.head_pos = nextReadNum;
        while (dG>0)
        {
            
            if (it->first == disk.head_pos - 1)
            {//进行读取
                
                
                //进行读取维护
                int req_id = readOne(disk,dG,it);
                if (req_id < 0)
                {//读取失败 令牌不足
                    break;
                    
                }
                else if (req_id > 0)
                {//有请求完成

                    it = disk.readVec.lower_bound(disk.head_pos - 1);
                    if (it == disk.readVec.end())
                    {
                        it = disk.readVec.begin();
                    }

                }
                else
                {
                    it++;
                    if (it == disk.readVec.end())
                    {
                        it = disk.readVec.begin();
                    }
                }
               
            }
            else
            {//无法读取
                
                //位置探测
               
                int passCount= it->first - (disk.head_pos - 1);
                if (passCount < 0 )
                {
                    passCount += disk.V;
                }
                bool usePass = passCount<= dG;
               
                if (usePass)
                {
                    pass(disk, dG, passCount);
                }
                else
                {
                    break;
                }
            }
        }

        std::cout << "#"<<std::endl;
    }

    vector<int> ret;//本次读取完成列表
    //清理前面删除的被删除了对象的请求，和输出已经完成读取的请求
    {
        auto it = m_active_reqs.begin();
        while (it != m_active_reqs.end())
        {
            if (it->isDone == true)
            {
                auto itObjReq = m_objReqMap.find(it->obj_id);
                for (auto preq = itObjReq->second.begin(); preq != itObjReq->second.end(); preq++)
                {
                    if ((*preq)->req_id == it->req_id)
                    {
                        itObjReq->second.erase(preq);
                        break;
                    }

                }
                if (itObjReq->second.size() == 0)
                {
                    m_objReqMap.erase(itObjReq);
                }

                ret.push_back(it->req_id);
                it = m_active_reqs.erase(it);
            }
            else
            {
                it++;
            }
        }
    }
    return ret;
 
}


void Request::jumpPos(Disk& aDisk, int aPos)
{
    if (aDisk.head_pos == aPos)
    {
        std::cout << "#" << std::endl;
    }
    else
    {
        std::cout << "j " << aPos << std::endl;
    }
    aDisk.readUse = 64;
    aDisk.head_pos = aPos;
}

void Request::pass(Disk& aDisk, int& aG, int aCount)
{
    if (aCount>aG)
    {
        aCount = aG;
    }
    for (int i = 0; i < aCount; i++)
    {
        std::cout << "p";
    }
    aG -= aCount;
    aDisk.head_pos += aCount;
    if (aDisk.head_pos>aDisk.V)
    {
        aDisk.head_pos -= aDisk.V;
    }
    aDisk.readUse = 64;
}

int Request::readOne(Disk& aDisk, int& aG, std::map<int, std::list<ReadRequest*>>::iterator& it)
{
    if (aG < aDisk.readUse)
    {
        return -1;
    }
    //进行读取维护
    int req_id = readUpdate(aDisk, aDisk.id-1, it);
   
    aG -= aDisk.readUse; //消耗令牌
    //更新读取消耗
    aDisk.readUse = std::max(16, int(std::ceil(aDisk.readUse * 0.8) + 0.1));
    //更新位置
    aDisk.head_pos++;
    if (aDisk.head_pos > aDisk.V)
    {
        aDisk.head_pos = 1;
    }
    std::cout << "r";
    return req_id;
}

int Request::diskFirstReqPos(Disk& aDisk, std::set<int>& aJumpedReq,int& aReqNum)
{
    for (auto& req: m_active_reqs)
    {
        if (aJumpedReq.count(req.req_id))
        {
            continue;
        }

        for (auto& replica : *req.replicas)
        {
            if (replica.disk_index +1  == aDisk.id)
            {//同一磁盘
                int ret = 0;
                for (size_t i = 0; i < req.blocks_done.size(); i++)
                {
                    if (req.blocks_done[i] == false)
                    {//没有被处理
                        ret = replica.units[i];
                        aReqNum = req.req_id;
                        break;
                    }
                }
                
        
                return ret;
            }
        }
    }
    return 0;
}

