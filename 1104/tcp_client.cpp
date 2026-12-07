#include <iostream>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

//1.搭骨架
//2.实现连接,socket
//3.实现接收，监听
//4.主函数调用
//测试验证

//public:int sockfd   struct sockaddr_in server_addr
//private:TcpClient(), ~TcpClient(),Connect(),Receive()

using namespace std;

#define SERVER_IP       "192.168.100.9"
#define SERVER_PROT     8080

class TcpClient
{
private:
        int sockfd;
        struct sockaddr_in server_addr;
        
public:
       //构造函数
       TcpClient(const string& ip, int port)
       {
         if(-1==(sockfd = socket(AF_INET, SOCK_STREAM,0)))
         {
            cerr<<"创建socket失败!"<<endl;
            return;
         }

         //初始化地址结构体
         memset(&server_addr, 0, sizeof(server_addr));
         server_addr.sin_family = AF_INET;
         server_addr.sin_port = htons(port);
         //将字符串IP转为网络字节序IP
         inet_pton(AF_INET,ip.c_str(),&server_addr.sin_addr);
         
       }        
       
       //析构函数
       ~TcpClient()
       {
         if(sockfd >= 0)
         {
            close(sockfd);
            cout <<"已断开连接，套接字已关闭。" <<endl;
         }
       }

       //3.连接服务端
       bool Connect()
       {
           if(-1 == connect(sockfd,(struct sockaddr*)&server_addr,sizeof(server_addr)))
           {
              cerr << "连接服务端失败！" << endl;
              return false;
           }
           cout << "连接成功 " <<endl;
           return true;
       }

       //阻塞等待并接收一条消息

       bool ReceiveMessage()
       {
          char buffer[1024] = {0};//接收缓冲区

          cout << "正在等待服务端发送消息"<<endl;

          int n = recv(sockfd,buffer,sizeof(buffer)-1,0);
          
          if(n>0)
          {
            cout << "收到消息"<< buffer <<endl;
          }else if(n==0)
          {
            cout << "服务器断开连接" <<endl;
          }else
          {
            cerr << "接收出现问题" <<endl;
          }

       }


};

int main()
{
    TcpClient client(SERVER_IP,SERVER_PROT);

    if(client.Connect())
    {
        while(1)
        {
             if(client.ReceiveMessage() == false)
             {
                break;
             }
             
        }
    }
    return 0;
}