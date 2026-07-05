#include<bits/stdc++.h>
#define N 100010
using namespace std;
int c;
int n,m;
vector<int> q[N];
struct ed
{
    int v,w,next;
}e[2*N];
int h[N];
int in[N];
int now;
set<pair<int,int> > qp;
/*void build(int u,int fa,int last)
{
    int temp=0;
    for(int i=h[u];i;i=e[i].next)
    {
        if(e[i].v!=last){
            build(e[i].v,fa,u);
            temp++;
        }
    }
    if(temp==0)
}*/
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c;
    cin>>n;
    int tot=0;
    for(int i=1;i<=n-1;i++)
    {
        int x,y,z;
        cin>>x>>y>>z;
        if(qp.count({x,y})!=0||qp.count({y,x})!=0)  continue;
        else    qp.insert({x,y});//cb
        if(x==y)    continue;
        in[x]++;
        in[y]++;
        e[++tot].v=y;
        e[tot].next=h[x];
        h[x]=tot;
        e[++tot].v=x;
        e[tot].next=h[y];
        h[y]=tot;
    }
    cin>>m;
   // if(c!=1&&c!=2)
  //{
    //    for(int i=1;i<=n;i++)
    //    {
   //         build(i,i,i);
    //    }
   // }
   // if(c==2)
    //{
    //    for(int i=1;i<=m;i++)
    //    {
   //         int s=0,t=0,ox=0,oy=0,r=0;
   //         cin>>s>>t>>ox>>oy>>r;
    //        if(s==t)   {cout<<1<<endl;continue;}
   //     }
   // }
    if(c==1)
    {
        int B=0;
        for(int i=1;i<=n;i++)//find
            if(in[i]!=1)    B=i;
        for(int i=1;i<=m;i++)
        {
            int s=0,t=0,ox=0,oy=0,r=0;
            cin>>s>>t>>ox>>oy>>r;
            if(s==B)
            {
                if(t==B)
                {
                    cout<<1<<endl;continue;
                }
                else
                {
                    if(ox==0)
                    {
                        if(oy==0)   //B-Ai
                        {
                            if(r==1)    {cout<<0<<endl;continue;}
                            else    {cout<<1<<endl;continue;}
                        }
                        else//B-Ai/B
                        {
                            if(r==1)    {cout<<1<<endl;continue;}
                            else       {cout<<2<<endl;continue;}
                        }
                    }
                    else  //ox=1
                    {
                        if(oy==1)//B/Ai-Ai
                        {
                            if(r==2)    {cout<<2<<endl;continue;}
                            else    if(r==1)    {cout<<1<<endl;continue;}
                                else    {cout<<2<<endl;continue;}
                        }
                        else //B/Ai-Ai/B
                        {
                            if(r==1) {cout<<2<<endl;continue;}
                            else    {cout<<4<<endl;continue;}
                        }
                    }
                }
            }
            else//s=Ai
            {
                if(t==B)
                {
                    if(ox==1&&oy==1)//Ai/B-Ai/B
                    {
                        if(r==1) {cout<<2<<endl;continue;}
                            else   {cout<<4<<endl;continue;}
                    }
                    if(ox==1&&oy==0)//Ai/B-B
                    {
                        if(r==1)    {cout<<1<<endl;continue;}
                        else     {cout<<2<<endl;continue;}
                    }
                    if(ox==0&&oy==1)//Ai-Ai/B
                    {
                        if(r==1)    {cout<<1<<endl;continue;}
                        else   {cout<<2<<endl;continue;}
                    }
                    if(ox==0&&oy==0)//Ai-B
                    {
                        if(r==1)    {cout<<0<<endl;continue;}
                        else    {cout<<1<<endl;continue;}
                    }
                }
                else//Ai-Aj
                {
                    if(s==t)    {cout<<1<<endl;continue;}
                    if(ox==0&&oy==0)
                    {
                        if(r==1||r==2)    {cout<<0<<endl;continue;}
                        else    {cout<<1<<endl;continue;}
                    }
                    if(ox==1&&oy==0)    //Ai/B-Aj
                    {
                        if(r==1)    {cout<<1<<endl;continue;}
                        else    if(r==2)    {cout<<2<<endl;continue;}
                        else    {cout<<3<<endl;continue;}
                    }
                    if(ox==0&&oy==1)//Ai-B/Aj
                    {
                        if(r==1)    {cout<<1<<endl;continue;}
                        else    if(r==2)    {cout<<2<<endl;continue;}
                            else    {cout<<3<<endl;continue;}
                    }
                    if(ox==1&&oy==1)//Ai/B-Aj/B
                    {
                        if(r==1)    {cout<<3<<endl;continue;}
                        else    if(r==2)    {cout<<5<<endl;continue;}
                        else   {cout<<6<<endl;continue;}
                    }
                }
            }
        }
    }
    return 0;
}
