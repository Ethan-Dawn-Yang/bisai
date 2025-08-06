#include <cstdio>
#include <cassert>
#include <cstdlib>

#include "Request.h"
#include "def.h"

using namespace std;
#include <thread>

int main()
{
    //unordered_map<int, Object> objects;          // 所有对象
    //unordered_map<int, ReadRequest> active_reqs; // 活跃的读取请求
    //queue<int> req_queue;                       // 请求处理队列
   

    //T:本次数据有 T + EXTRA_TIME 个时间片，1<= T <=86400
    //M:对象标签数，1<= M <=16
    //N:存储系统中的硬盘个数，3<= N <=10
    //V:存储系统中每个硬盘的存储单元个数，1<= V <=16384
    //G:每个磁头每个时间片最多消耗的令牌个数，64<= G <=1000
   
    //while (true)
    //{
    //    int a = 0;
    //}
    /*****************************************1.预处理**************************************************/
    
    int T, M, N, V, G;
    cin >> T >> M >> N >> V >> G;

    int block_sum = 0;
    //删除、写入、读出三种操作
    for (int k = 0; k < 3; k++)
    {
        for (int i = 1; i <= M; i++) //i为对象标签
        {
            for (int j = 1; j <= (T - 1) / FRE_PER_SLICING + 1; j++) //j时间片编号ID
            {
                //scanf("%*d");//判题器输入的i对象的j时间片对应操作的对象大小（对象块数量）之和
                cin >> block_sum;
            }
        }
    }
    cout << "OK" << endl;
    fflush(stdout);


    vector<Disk> disks;
    disks.resize(N);
    for (int i = 0; i < N; i++)
    {
        disks[i].id = i + 1;
        disks[i].V = V;
        disks[i].preScam = std::min(G * 0.0,double(V));
        //disks[i].readVec.assign(V,0);
    }

    shared_ptr<Request> pRequest = make_shared<Request>(disks);
    // Request* pRequest = new Request(disks);

    /********************************************每个时间片交互***************************************/
    for (int t = 1; t <= T + EXTRA_TIME; t++) 
    {
        pRequest->timestamp_action(t);
        pRequest->delete_action();
        pRequest->write_action();
        pRequest->read_action(G, V);
    }
	return 0;
}