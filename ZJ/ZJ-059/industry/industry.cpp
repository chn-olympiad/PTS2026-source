#include<bits/stdc++.h>
#define fr(i,l,r) for(int i=l;i<=r;i++)
#define gr(i,r,l) for(int i=r;i>=l;i--)
using namespace std;
inline int read(){
    int x=0;char ch=getchar();bool fg=0;
    while(!isdigit(ch)) fg^=(ch=='-'),ch=getchar();
    while(isdigit(ch)) x=(x<<3)+(x<<1)+ch-'0',ch=getchar();
    return fg?(~(x-1)):x;
}
const int N=1e5+10;
struct node{
    vector<bool>g;
    node(){g.clear();}
}ip[N];
vector<node>p[N];
vector<int>f[N];
int fb[N],flg[N],dep[N];
void pls(node &x,node y){
    for(int v:y.g) x.g.push_back(v);
}
bool operator>(node x,node y){
    int len=min(x.g.size(),y.g.size());
    fr(i,0,len-1){
        if(x.g[i]>y.g[i]) return 1;
        if(x.g[i]<y.g[i]) return 0; 
    }
    return x.g.size()>y.g.size();
}
bool cmp(node x,node y){return x>y;}
void dfs(int x,int fa){
    fb[x]=fa;
    if(f[x].size()==1&&f[x][0]==fa)
        {ip[x].g.push_back(0);return;}
    for(int v:f[x]) if(v!=fa) dfs(v,x);
    ip[x].g.push_back(1);
    sort(p[x].begin(),p[x].end(),cmp);
    for(node v:p[x]) pls(ip[x],v);
    ip[x].g.push_back(1),p[x].clear(); int iq=fb[x];
    while(iq) p[iq].push_back(ip[x]),iq=fb[iq];
}
void dfs2(int x,int fa){
    fb[x]=fa,dep[x]=dep[fa]+1;
    for(int v:f[x]) if(v!=fa) dfs2(v,x);
}
int wrk(int x,int y,int r){
    if(x==y) return 1;
    if(x&&y) return r<=2?0:1;
    return r==1?0:1;
}
int c,n,m;
vector<int>st,ed;
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    c=read(),n=read();
    fr(i,1,n-1){
        int x=read(),y=read();
        f[x].push_back(y),f[y].push_back(x);
    }
    m=read();
    if(c>=3&&c<=11){
        while(m--){
            int xa=read(),xb=read(),oa=read(),ob=read(),r=read();
            dfs(xa,0);int ans=0;
            fr(i,1,n) if(ip[i]>ip[xb]) ans++;
            printf("%d\n",(ans<r)?1:0);
            fr(i,1,n) ip[i].g.clear();
        }
    }
    else if(c==1){
        int id=1;
        fr(i,1,n) if(f[i].size()>1) id=i;
        while(m--){
            int xa=read(),xb=read(),oa=read(),ob=read(),r=read();
            if(xa==xb) {printf("1\n");continue;}
            if(n==2) printf("%d\n",(oa+1)*r);
            else{
                st.clear(),ed.clear();
                int ans=0;
                if(oa){
                    st.push_back(0),st.push_back(1);
                    if(id!=xa&&id!=xb) st.push_back(2); 
                }
                else st.push_back(id==xa?0:1);
                if(ob){
                    ed.push_back(0),ed.push_back(1);
                    if(id!=xa&&id!=xb) ed.push_back(2); 
                }
                else ed.push_back(id==xb?0:(oa?1:2));
                for(int u:st) for(int v:ed) ans+=wrk(u,v,r);
                printf("%d\n",ans);
            }
        }
        //赤道真实了，近1h获得4pts
    }
    else if(c==2){
        dfs2(1,0);
        while(m--){
            int xa=read(),xb=read(),oa=read(),ob=read(),r=read();
            if(oa&&ob){
                int ans=1;
                while(xa!=xb){
                    if(dep[xa]<dep[xb]) xb=fb[xb];
                    else xa=fb[xa]; ans++;
                }
                printf("%d\n",ans);
            }
            else if(oa||ob) printf("1\n");
            else printf("%d\n",xa==xb?1:0);
        }
    }
    else printf("0\n");
    return 0;
}
/*
是不是该写退役感言了。
还有1h，我真做不出来分了
先sto sjz2010 zesqwq
然后 祝各位高二的学长好运吧
Day2 情况简述：30min通过T1,然后3.5h喜提T2 12pts,T3 16pts
进不了D类，该滚去搞whk了/ll
实力不如别人，也没什么好抱怨的了
AFO ——written by hepp
唉，我咋这么菜
*/