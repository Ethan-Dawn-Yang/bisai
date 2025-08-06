#pragma once
#include <cstdio>
#include <cassert>
#include <cstdlib>

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <list>
#include <set>
#include <queue>
#include <algorithm>
#include <cmath>
#include <memory>

using namespace std;

#define MAX_DISK_NUM (10 + 1)               //最大硬盘个数
#define MAX_DISK_SIZE (16384 + 1)           //每个硬盘的最大存储单元个数
#define MAX_REQUEST_NUM (30000000 + 1)      //最大请求个数
#define MAX_OBJECT_NUM (100000 + 1)         //最大对象个数
#define REP_NUM (3)                         //副本个数
#define FRE_PER_SLICING (1800)              //
#define EXTRA_TIME (105)                    //





struct ObjectReplica {
    int disk_index;
    vector<int> units;              // 每个块对应的存储单元
};

struct Object {
    int id, size, tag;
    vector<ObjectReplica> replicas; // 三个副本的存储信息
};

struct ReadRequest {
    int req_id, obj_id;
    bool isDel;         //已经删除 不生效
    bool isDone;        //已经读取完成
    vector<bool> blocks_done;       // 记录每个块是否被读取
    vector<ObjectReplica>* replicas; // 三个副本的存储信息
};

typedef std::pair<int, std::list<ReadRequest*>> ReqItem;

struct Disk {
    int id;
    std::set<int> used_units;  // 已占用的存储单元
    int V;
    int preScam;                //提前检测数量阈值，判断开始是否使用跳转.可以调整
    int head_pos = 1;               // 磁头当前位置
    int last_token = 0;             // 上一次动作消耗的令牌
    char last_action = ' ';         // 上一次动作类型
    int readUse = 64;               // 读取消耗
    std::map<int, std::list<ReadRequest*>> readVec;       // 当为正数时 为请求ID号 ,为负数时为待读取技术，需要查询是哪些请求使用
    int readCount = 0;                  // 待读取的计数
    int dataMaxPos = 0;                 //存储的最大数据位置
};