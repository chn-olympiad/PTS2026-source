#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
int cid,n,m;
const int nr=2010;
vector<int>v[nr];
int fa[nr],dfn[nr],dfncur,sz[nr];
int sta[nr][2][nr][2];
//0 zishu 1 zishudebuji
//1< 2> 3=
void dfs(int x,int last)
{
    sz[x]=1;fa[x]=last;
    dfn[x]=++dfncur;
    for(auto y:v[x])
        if(y!=last)
        {
            dfs(y,x);
            sz[x]+=sz[y];
        }
}
struct node{
    int x,type;
}a[nr],b[nr],c[nr<<1];
int cura,curb,cur;
void solve(int x,int tpx,int y,int tpy);
bool cmp(node x,node y){
    solve(x.x,x.type,y.x,y.type);
    int res=sta[x.x][x.type][y.x][y.type];
    if(res==2)return 1;
    else return 0;
}
void solve(int x,int tpx,int y,int tpy)
{
    if(sta[x][tpx][y][tpy])return;
    cura=curb=0;
    if(tpx==0)
    {
        for(auto z:v[x])
            if(z!=fa[x])a[++cura]={z,0};
    }
    else
    {
        if(x>1)
        {
            int now=fa[x];
            for(auto z:v[now])
                if(z!=x)
                {
                    if(z==fa[now])a[++cura]={now,1};
                    else a[++cura]={z,0};
                }
        }
    }
    if(tpy==0)
    {
        for(auto z:v[y])
            if(z!=fa[y])b[++curb]={z,0};
    }
    else
    {
        if(y>1)
        {
            int now=fa[y];
            for(auto z:v[now])
                if(z!=y)
                {
                    if(z==fa[now])b[++curb]={now,1};
                    else b[++curb]={z,0};
                }
        }
    }
    sort(a+1,a+cura+1,cmp);
    sort(b+1,b+curb+1,cmp);
    for(int i=1;i<=min(cura,curb);i++)
    {
        solve(a[i].x,a[i].type,b[i].x,b[i].type);
        int res=sta[a[i].x][a[i].type][b[i].x][b[i].type];
        if(res==3)continue;
        sta[x][tpx][y][tpy]=res;
        sta[y][tpy][x][tpx]=3-res;
        return;
    }
    if(cura>curb)sta[x][tpx][y][tpy]=2,sta[y][tpy][x][tpx]=1;
    else if(cura<curb)sta[x][tpx][y][tpy]=1,sta[y][tpy][x][tpx]=2;
    else sta[x][tpx][y][tpy]=sta[y][tpy][x][tpx]=3;
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>cid>>n;
    for(int i=1;i<n;i++)
    {
        int x,y;
        cin>>x>>y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    if(cid<=8)
    {
        dfs(1,0);
        for(int i=1;i<=n;i++)
            for(int j=0;j<=(i==1?0:1);j++)c[++cur]={i,j};
        for(int i=1;i<=n;i++)
            for(int j=0;j<=1;j++)
                for(int k=i+1;k<=n;k++)
                    for(int p=0;p<=1;p++)
                        solve(i,j,k,p);
        sort(c+1,c+cur+1,cmp);
        //for(int i=1;i<=cur;i++)cout<<c[i].x<<" "<<c[i].type<<endl;
        //cout<<sta[1][1][3][0]<<"????"<<endl;
        cin>>m;
        while(m--)
        {
            int x,y,ox,oy,r;
            cin>>x>>y>>ox>>oy>>r;
            if(x==y)
            {
                cout<<"1\n";
                continue;
            }
            node now;
            if(dfn[y]>=dfn[x]&&dfn[y]<=dfn[x]+sz[x]-1)now.x=y,now.type=0;
            else
            {
                if(dfn[x]>=dfn[y]&&dfn[x]<=dfn[y]+sz[y]-1)
                {
                    for(auto z:v[y])
                        if(z!=fa[y])
                        {
                            if(dfn[x]>=dfn[z]&&dfn[x]<=dfn[z]+sz[z]-1)
                            {
                                now.x=z,now.type=1;
                                break;
                            }
                        }
                }
                else now.x=y,now.type=0;
            }
            //cout<<now.x<<" "<<now.type<<endl;
            int tmp=0,tmp2=0;
            for(int i=1;i<=cur;i++)
            {
                if(c[i].x==x&&c[i].type==0);
                else if(fa[c[i].x]==x&&c[i].type==1);
                else
                {
                    if(dfn[c[i].x]>dfn[x]&&dfn[c[i].x]<=dfn[x]+sz[x]-1)
                    {
                        if(c[i].type==0)
                        {
                            tmp2++;
                            //cout<<i<<","<<endl;
                            tmp+=(sta[c[i].x][c[i].type][now.x][now.type]==2);
                        }
                    }
                    else if(dfn[x]>=dfn[c[i].x]&&dfn[x]<=dfn[c[i].x]+sz[c[i].x]-1)
                    {
                        if(c[i].type==1)
                        {
                            //cout<<i<<","<<endl;
                            tmp2++;
                            tmp+=(sta[c[i].x][c[i].type][now.x][now.type]==2);
                        }
                    }
                    else
                    {
                        if(c[i].type==0)
                        {
                            tmp2++;
                            //cout<<i<<","<<endl;
                            tmp+=(sta[c[i].x][c[i].type][now.x][now.type]==2);
                        }
                    }
                }
                if(c[i].x==now.x&&c[i].type==now.type)
                {
                    tmp+=2;
                    //cout<<tmp<<" ";
                    break;
                }
            }
            //cout<<r<<" ";
            if(tmp<=r)cout<<"1\n";
                    else cout<<"0\n";
                //cout<<tmp2<<" "<<n-1<<endl;
        }
    }
    return 0;
}
