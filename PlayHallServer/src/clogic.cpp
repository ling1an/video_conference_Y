#include "clogic.h"

void CLogic::setNetPackMap()
{
    NetPackMap(DEF_PACK_REGISTER_RQ)    = &CLogic::RegisterRq;
    NetPackMap(DEF_PACK_LOGIN_RQ)       = &CLogic::LoginRq;
    NetPackMap(DEF_PACK_CREATEROOM_RQ)  = &CLogic::CreateRoomRq;
    NetPackMap(DEF_PACK_JOINROOM_RQ)    = &CLogic::JoinRoomRq;
    NetPackMap(DEF_PACK_LEAVEROOM_RQ)    =&CLogic::LeaveRoomRq;
    NetPackMap(DEF_PACK_AUDIO_FRAME)    =&CLogic::AudioRoomRq;
    NetPackMap(DEF_PACK_VIDEO_FRAME)    =&CLogic::VedioRoomRq;

}

#define _DEF_COUT_FUNC_    cout << "clientfd:"<< clientfd << __func__ << endl;

//注册
void CLogic::RegisterRq(sock_fd clientfd,char* szbuf,int nlen)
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
                return;
            }
        }

    m_tcp->SendData( clientfd, (char*)&rs , sizeof(rs) );

    cout << "clientfd:"<< clientfd << __func__ << endl;
    _DEF_COUT_FUNC_
   printf("logic");
}

void CLogic::LoginRq(int clientfd, char *szbuf, int nlen)
{
    printf("clientfd:%d LoginRq\n",clientfd);
    //拆包 手机号密码
    STRU_LOGIN_RQ *rq=(STRU_LOGIN_RQ*)szbuf;
    STRU_LOGIN_RS rs;

    char strsql[1024];
    list<string> resList;
    sprintf( strsql ,"select password, id, name from t_user where tel = '%s';",rq->m_tel );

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

    m_tcp->SendData( clientfd, (char*)&rs , sizeof(rs) );

    }
}

void CLogic::CreateRoomRq(int clientfd, char *szbuf, int nlen)
{
    printf("cliebtfd:%d CreateRoomRq\n",clientfd);
    //拆包
    STRU_CREATEROOM_RQ *rq=(STRU_CREATEROOM_RQ*)szbuf;
    //房间好1-8位
    int roomid=0;

    do{
        roomid=rand()%999+1;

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
    SendData(clientfd,(char*)&rs,sizeof(rs));
}

void CLogic::JoinRoomRq(int clientfd, char *szbuf, int nlen)
{
    printf("clientfd:%d JoinRoomRq\n",clientfd);

    // 拆包
    STRU_JOINROOM_RQ*rq=(STRU_JOINROOM_RQ*) szbuf;
    STRU_JOINROOM_RS rs;

    // 查看房间是否存在
    if(!m_mapIDToRoomId.IsExist(rq->m_RoomId))
    {
        // 不存在 返回失败
        rs.m_lResult=0;
        SendData(clientfd,(char*)&rs,sizeof(rs));
        printf("1\n");
        return;
    }

    // 存在 返回成功
    rs.m_lResult=1;
    rs.m_RoomId = rq->m_RoomId;

    SendData(clientfd,(char*)&rs,sizeof(rs));

    if(!m_mapIDToUserInfo.IsExist(rq->m_UserId)) {
        return;
    }

    UserInfo*joiner =m_mapIDToUserInfo.find(rq->m_UserId);
    STRU_ROOM_MEMBER_RQ joinrq;
    joinrq.m_UserId=rq->m_UserId;
    strcpy(joinrq.m_szUser,joiner->m_userName);

    // 根据房间号拿到房间成员列表
    list<int> lstRoomMem=m_mapIDToRoomId.find(rq->m_RoomId);

    // 先将新成员添加到房间列表
    lstRoomMem.push_back(rq->m_UserId);
    m_mapIDToRoomId.insert(rq->m_RoomId,lstRoomMem);

    // 遍历列表 发送信息
    printf("222\n");
    for(auto ite=lstRoomMem.begin();ite!=lstRoomMem.end();++ite)
    {
        int Memid=*ite;
        if(!m_mapIDToUserInfo.IsExist(Memid)) continue;

        UserInfo* memInfo=m_mapIDToUserInfo.find(Memid);

        STRU_ROOM_MEMBER_RQ memrq;
        memrq.m_UserId=memInfo->m_id;
        strcpy(memrq.m_szUser,memInfo->m_userName);

        // 把加入人的信息发送给每一个房间内成员
        if(Memid != rq->m_UserId) {  // 新增判断：不是新成员才发送
            SendData(memInfo->m_sockfd,(char*)&joinrq,sizeof(joinrq));
        }

        // 只有当是新加入的用户时，才发送所有成员信息
        if(Memid == rq->m_UserId) {
            // 发送所有成员信息给新加入的用户
            for(auto it = lstRoomMem.begin(); it != lstRoomMem.end(); ++it) {
                int memberId = *it;
                if(!m_mapIDToUserInfo.IsExist(memberId)) continue;

                UserInfo* memberInfo = m_mapIDToUserInfo.find(memberId);
                STRU_ROOM_MEMBER_RQ newMemRq;
                newMemRq.m_UserId = memberInfo->m_id;
                strcpy(newMemRq.m_szUser, memberInfo->m_userName);
                SendData(clientfd, (char*)&newMemRq, sizeof(newMemRq));
            }
        }
    }
    printf("333\n");
}


//离开房间请求
void CLogic::LeaveRoomRq(int clientfd, char *szbuf, int nlen)
{
    // 1. 拆包：解析客户端发送的“离开请求”（RQ）
    STRU_LEAVEROOM_RQ* rq = (STRU_LEAVEROOM_RQ*)szbuf;
    printf("收到用户%d离开房间%d的请求\n", rq->m_nUserId, rq->m_RoomId);

    // 2. 检查房间是否存在
    if (!m_mapIDToRoomId.IsExist(rq->m_RoomId)) {
        printf("房间%d不存在，无需处理\n", rq->m_RoomId);
        return;
    }

    // 3. 获取房间成员列表（注意：用引用&，避免拷贝，后续修改才会同步到原列表）
    // 原代码：list<int> lst = m_mapIDToRoomId.find(rq->m_RoomId); // 拷贝，修改无效
    list<int> lst = m_mapIDToRoomId.find(rq->m_RoomId); // 改为引用！

    // 4. 构造“离开通知”包（RS）：设置正确的type，给其他客户端
    STRU_LEAVEROOM_RS rs;
    //rs.type = DEF_PACK_LEAVEROOM_RS;          // 关键：通知类型，客户端能识别
    rs.m_nUserId = rq->m_nUserId;             // 离开者ID（客户端用这个移除窗口）
    rs.m_RoomId = rq->m_RoomId;               // 房间ID（客户端校验房间）

    // 5. 遍历房间成员，转发通知给其他用户，并移除离开者
    for (auto ite = lst.begin(); ite != lst.end();) {
        int userid = *ite;
        if (userid == rq->m_nUserId) {
            // 5.1 移除当前离开的用户（引用lst，修改会同步到m_mapIDToRoomId）
            printf("从房间%d中移除用户%d\n", rq->m_RoomId, userid);
            ite = lst.erase(ite);
        } else {
            // 5.2 给其他在线用户发送“离开通知”（RS包，而非原RQ包）
            if (m_mapIDToUserInfo.IsExist(userid)) {
                UserInfo* info = m_mapIDToUserInfo.find(userid);
                // 发送RS包（结构体+长度），而非原szbuf（RQ包）
                SendData(info->m_sockfd, (char*)&rs, sizeof(STRU_LEAVEROOM_RS));
                printf("向用户%d发送离开通知：用户%d已离开房间%d\n",
                       userid, rs.m_nUserId, rs.m_RoomId);
            } else {
                printf("用户%d不在线，跳过发送离开通知\n", userid);
            }
            ++ite;
        }
    }

    // 6. 若房间无成员，删除房间
    if (lst.size() == 0) {
        printf("房间%d已无成员，删除房间\n", rq->m_RoomId);
        m_mapIDToRoomId.erase(rq->m_RoomId);
        return;
    }

    // 7. （可选）原代码用insert更新列表，但因为用了引用，这里无需再insert
    // m_mapIDToRoomId.insert(rq->m_RoomId, lst); // 引用已修改原列表，可注释
}


////音频数据从客户端发来
//int type;
//int userId;
//int roomId;
//int min;
//int sec;
//int msec;
//QByteArray audioFrame;
void CLogic::AudioRoomRq(int clientfd, char *szbuf, int nlen)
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

void CLogic::VedioRoomRq(int clientfd, char *szbuf, int nlen)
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
