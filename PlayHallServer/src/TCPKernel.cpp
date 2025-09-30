#include<TCPKernel.h>
#include "packdef.h"
#include<stdio.h>
#include<sys/time.h>
#include"clogic.h"

using namespace std;


//设置网络协议映射
void TcpKernel::setNetPackMap()
{
    //清空映射
    bzero( m_NetPackMap , sizeof(m_NetPackMap) );

    //协议映射赋值
    //m_logic->setNetPackMap();


        NetPackMap(DEF_PACK_REGISTER_RQ)    = &CLogic::RegisterRq;
        NetPackMap(DEF_PACK_LOGIN_RQ)       = &CLogic::LoginRq;
        NetPackMap(DEF_PACK_CREATEROOM_RQ)  = &CLogic::CreateRoomRq;
        NetPackMap(DEF_PACK_JOINROOM_RQ)    = &CLogic::JoinRoomRq;
        NetPackMap(DEF_PACK_LEAVEROOM_RQ)    =&CLogic::LeaveRoomRq;
        NetPackMap(DEF_PACK_AUDIO_FRAME)    =&CLogic::AudioRoomRq;
        NetPackMap(DEF_PACK_VIDEO_FRAME)    =&CLogic::VedioRoomRq;


}


TcpKernel::TcpKernel()
{

}

TcpKernel::~TcpKernel()
{
    if( m_logic ) delete m_logic;
}

TcpKernel *TcpKernel::GetInstance()
{
    static TcpKernel kernel;
    return &kernel;
}

int TcpKernel::Open( int port)
{
    initRand();

    m_sql = new CMysql;
    // 数据库 使用127.0.0.1 地址  用户名root 密码colin123 数据库 wechat 没有的话需要创建 不然报错
    if(  !m_sql->ConnectMysql( _DEF_DB_IP , _DEF_DB_USER, _DEF_DB_PWD, _DEF_DB_NAME )  )
    {
        printf("Conncet Mysql Failed...\n");
        return FALSE;
    }
    else
    {
        printf("MySql Connect Success...\n");
    }
    //初始网络
    m_tcp = new Block_Epoll_Net;
    bool res = m_tcp->InitNet( port , &TcpKernel::DealData ) ;
    if( !res )
        err_str( "net init fail:" ,-1);


    m_logic = new CLogic(this);

    setNetPackMap();

    return TRUE;
}

void TcpKernel::Close()
{
    m_sql->DisConnect();

}

//注册
void TcpKernel::RegisterRq(int clientfd,char* szbuf,int nlen)  //unused parameter 'nlen'
{
    printf("clientfd:%d RegisterRq\n", clientfd);
    //1.拆包
    STRU_REGISTER_RQ * rq = (STRU_REGISTER_RQ *)szbuf;
    STRU_REGISTER_RS rs;
    rs.m_type = DEF_PACK_REGISTER_RS;
    printf("RS...\n");
    //获取tel password name
    //查表 t_user 根据tel 查tel
    char sqlStr[1024]={0};/**/;
    sprintf( sqlStr ,"select tel from t_user where tel = '%s';",rq->m_tel );
    list<string> resList;
    if( !m_sql->SelectMysql(sqlStr , 1, resList) )
    {
        printf("SelectMysql error: %s \n", sqlStr);
        return;
    }
    //有 user存在 返回
    if( resList.size() > 0){
        rs.m_result = tel_is_exist;
    }else{
        //没有 查表 t_user 根据name 查name name有没有
        char sqlStr[1024]={0};/**/
        resList.clear();
        sprintf( sqlStr ,"select name from t_user where name = '%s';",rq->m_name );
        if( !m_sql->SelectMysql(sqlStr , 1, resList) )
        {
            printf("SelectMysql error: %s \n", sqlStr);
            return;
        }
        if( resList.size() > 0 )
        {
            //有 name存在 返回
            rs.m_result = name_is_exist;
        }else{
            //没有 写表 tel pass name 头像和签名的默认值 返回注册成功
            rs.m_result = register_success;
            sprintf( sqlStr ,"insert into t_user( tel, password , name , icon , feeling )values('%s','%s','%s',1,'比较懒,什么也没写')",rq->m_tel,rq->m_password ,rq->m_name );
            if( !m_sql->UpdataMysql(sqlStr) )
            {
                printf("UpdataMysql error: %s \n", sqlStr);
            }
        }
    }
    m_tcp->SendData( clientfd, (char*)&rs , sizeof(rs) );

}

void TcpKernel::LoginRq(int clientfd, char *szbuf, int nlen)
{
    printf("clientfd:%d LoginRq\n",clientfd);
    //拆包 手机号密码
    STRU_LOGIN_RQ *rq=(STRU_LOGIN_RQ*)szbuf;
    STRU_LOGIN_RS rs;

    char strsql[1024];
    list<string> resList;
    sprintf( strsql ,"select password,id,name from t_user where tel = '%s';",rq->m_tel );

    if( !m_sql->SelectMysql(strsql , 3, resList) )
    {
        printf("SelectMysql error: %s \n", strsql);
        return;
    }

    if( resList.size() == 0){
        //先查用戶名是否存在
        rs.m_lResult = user_not_exist;
    }else{
        //查到了 验证pass是否一致
        if(strcmp(rq->m_password,resList.front().c_str())!=0){
            //不一致 返回密码错误
            rs.m_lResult=password_error;
        }else{
            //一致 sock要存起来 id-》 sock映射 （为了通信）
            resList.pop_front();
            int id=atoi(resList.front().c_str());
            resList.pop_front();
            //sock保存起来 id->sock映射（为了通信）
            UserInfo* pInfo=new UserInfo;
            pInfo->m_id=id;
            pInfo->m_roomid=0;
            pInfo->m_sockfd=clientfd;

            strcpy(pInfo->m_userName,resList.front().c_str());
            resList.pop_front();

            //判断id是否在线，在线的话强制下线，不在线
            if(m_mapIDToUserInfo.IsExist(pInfo->m_id)){

                //强制下线
            }
            m_mapIDToUserInfo.insert(pInfo->m_id,pInfo);
            //写返回包 返回 带id和结果
            rs.m_UserID=id;
            rs.m_lResult=login_success;
            strcpy(rs.m_name,pInfo->m_userName);
        }


        char sqlStr[1024]={0};/**/
        resList.clear();
        sprintf( sqlStr ,"select name from t_user where name = '%s';",rq->m_tel );
        if( !m_sql->SelectMysql(sqlStr , 1, resList) )
        {
            printf("SelectMysql error: %s \n", sqlStr);
            return;
        }
        if( resList.size() > 0 )
        {
            //有 name存在 返回
            rs.m_lResult = name_is_exist;
        }else{
            //没有 写表 tel pass name 头像和签名的默认值 返回注册成功
            rs.m_lResult = register_success;
            //sprintf( sqlStr ,"insert into t_user( tel, password , name , icon , feeling )values('%s','%s','%s',1,'比较懒,什么也没写')",rq->m_tel,rq->m_password ,rq->m_name );
            if( !m_sql->UpdataMysql(sqlStr) )
            {
                printf("UpdataMysql error: %s \n", sqlStr);
            }
        }
    }
    m_tcp->SendData( clientfd, (char*)&rs , sizeof(rs) );

}

//随机数初始化
void TcpKernel::initRand()
{
    struct timeval time;
    gettimeofday( &time , NULL);
    srand( time.tv_sec + time.tv_usec );
}

void TcpKernel::DealData(sock_fd clientfd,char *szbuf,int nlen)
{
    PackType type = *(PackType*)szbuf;
    if( (type >= DEF_PACK_BASE) && ( type < DEF_PACK_BASE + DEF_PACK_COUNT) )
    {
        PFUN pf = NetPackMap( type );
        if( pf )
        {
            (TcpKernel::GetInstance()->m_logic->*pf)( clientfd , szbuf , nlen);
        }
    }

    return;
}

void TcpKernel::EventLoop()
{
    printf("event loop\n");
    m_tcp->EventLoop();
}

void TcpKernel::SendData(sock_fd clientfd, char *szbuf, int nlen)
{
    m_tcp->SendData(clientfd , szbuf ,nlen );
}

void TcpKernel::CreateRoomRq(int clientfd, char *szbuf, int nlen)
{
    printf("cliebtfd:%d CreateRoomRq\n",clientfd);
    //拆包
    STRU_CREATEROOM_RQ *rq=(STRU_CREATEROOM_RQ*)szbuf;
    //房间好1-8位
    int roomid=0;

    do{
        roomid=rand()%99999999+1;

    }while(m_mapIDToRoomId.IsExist(roomid));
    list<int> lst;
    lst.push_back(rq->m_UserId);
    m_mapIDToRoomId.insert(roomid,lst);
    printf("rootid=%d\n",roomid);
    //随机数 得到房间号，看有没有房间号，可能循环随机 map roomid -》list

    //回复
    STRU_CREATEROOM_RS rs;
    rs.m_RoomId=roomid;
    rs.m_lResult=1;
    m_tcp->SendData(clientfd,(char*)&rs,sizeof(rs));
}

void TcpKernel::JoinRoomRq(int clientfd, char *szbuf, int nlen)
{
    printf("clientfd:%d JoinRoomRq\n",clientfd);

    //拆包
    STRU_JOINROOM_RQ*rq=(STRU_JOINROOM_RQ*) szbuf;
    STRU_JOINROOM_RS rs;
    //查看房间是否存在
    if(!m_mapIDToRoomId.IsExist(rq->m_RoomId))
    {
        //不存在 返回失败
        rs.m_lResult=0;
        SendData(clientfd,(char*)&rs,sizeof(rs));
        printf("失败了\n");
        return;
    }
        //存在 返回成功
        rs.m_lResult=1;
        rs.m_RoomId = rq->m_RoomId;
        SendData(clientfd,(char*)&rs,sizeof(rs));

        if(!m_mapIDToUserInfo.IsExist(rq->m_UserId)) return;
        UserInfo*joiner =m_mapIDToUserInfo.find(rq->m_UserId);
        STRU_ROOM_MEMBER_RQ joinrq;
        joinrq.m_UserId=rq->m_UserId;
        strcpy(joinrq.m_szUser,joiner->m_userName);
        //自己给自己更新一个加入房间
        SendData(clientfd,(char*)&joinrq,sizeof(joinrq));
    //根据房间号拿到房间成员列表
    list<int> lstRoomMem=m_mapIDToRoomId.find(rq->m_RoomId);
    //遍历列表  呼唤信息
    for(auto ite=lstRoomMem.begin();ite!=lstRoomMem.end();++ite)
    {
        int Memid=*ite;
        if(!m_mapIDToUserInfo.IsExist(Memid)) continue;

        UserInfo* memInfo=m_mapIDToUserInfo.find(Memid);

        STRU_ROOM_MEMBER_RQ memrq;
        memrq.m_UserId=memInfo->m_id;
        strcpy(memrq.m_szUser,memInfo->m_userName);

        //把加入人的信息发送给每一个房间内成员
        SendData(memInfo->m_sockfd,(char*)&joinrq,sizeof(joinrq));
        //房间内成员的每个人信息发给加入人
        SendData(clientfd,(char*)&memrq,sizeof(memrq));
    }
    //加入人添加到房间列表
    lstRoomMem.push_back(rq->m_UserId);
    m_mapIDToRoomId.insert(rq->m_RoomId,lstRoomMem);

}
//离开房间
void TcpKernel::LeaveRoomRq(int clientfd, char *szbuf, int nlen)
{
    printf("clientfd:%d JoinRoomRq\n",clientfd);
    //拆包
    STRU_LEAVEROOM_RQ*rq=(STRU_LEAVEROOM_RQ*)szbuf;
    //看房见是否存在
    if(!m_mapIDToRoomId.IsExist(rq->m_RoomId)){
        return;
    }

    //房间存在，获得用户列表
    list<int> lst=m_mapIDToRoomId.find(rq->m_RoomId);

    //遍历每个用户，用户是否在线，在线转发
    for(auto ite=lst.begin();ite!=lst.end();){
        int userid=*ite;
        if(userid==rq->m_nUserId){
            //是不是自己，如果是自己从列表中移除
            ite=lst.erase(ite);

        }else{
            if(m_mapIDToUserInfo.IsExist(userid)){
                UserInfo *info =m_mapIDToUserInfo.find(userid);
                SendData(info->m_sockfd,szbuf,nlen);
            }
            ++ite;
        }

    }
    //列表count是否为空
    if(lst.size()==0){

        m_mapIDToRoomId.erase(rq->m_RoomId);
        return;
    }
    m_mapIDToRoomId.insert(rq->m_RoomId,lst);

}

////音频数据从客户端发来
//int type;
//int userId;
//int roomId;
//int min;
//int sec;
//int msec;
//QByteArray audioFrame;
void TcpKernel::AudioRoomRq(int clientfd, char *szbuf, int nlen)
{

    printf("clientfd:%d AUdio---\n",clientfd);
    //拆包
    char* tmp =szbuf;
    //跳过type
    tmp +=sizeof(int);

    //获取userID
    int uid=*(int*)tmp;
    //跳过userid
    tmp+= sizeof(int);

    //获取roomid
    int roomid=*(int*)tmp;
    //看房间存不存在
    if(!m_mapIDToRoomId.IsExist(roomid)) return;
    list<int> lst=m_mapIDToRoomId.find(roomid);

    //获取链表
    for(auto ite=lst.begin();ite!=lst.end();++ite)
    {
        //看是否在线 转发
        int userid=*ite;
        //屏蔽掉自己 不转发
        if(uid==userid) continue;
        if(!m_mapIDToUserInfo.IsExist(userid)) continue;
        UserInfo *userinfo =m_mapIDToUserInfo.find(userid);
        SendData(userinfo->m_sockfd,szbuf,nlen);


    }


    //
}

void TcpKernel::VedioRoomRq(int clientfd, char *szbuf, int nlen)
{
    printf("clientfd:%d Vedio---\n",clientfd);
    //拆包
    char* tmp =szbuf;
    //跳过type
    tmp +=sizeof(int);

    //获取userID
    int uid=*(int*)tmp;
    //跳过userid
    tmp+= sizeof(int);

    //获取roomid
    int roomid=*(int*)tmp;
    //看房间存不存在
    if(!m_mapIDToRoomId.IsExist(roomid)) return;
    list<int> lst=m_mapIDToRoomId.find(roomid);

    //获取链表
    for(auto ite=lst.begin();ite!=lst.end();++ite)
    {
        //看是否在线 转发
        int userid=*ite;
        //屏蔽掉自己 不转发
        if(uid==userid) continue;
        if(!m_mapIDToUserInfo.IsExist(userid)) continue;
        UserInfo *userinfo =m_mapIDToUserInfo.find(userid);
        SendData(userinfo->m_sockfd,szbuf,nlen);

}
}

