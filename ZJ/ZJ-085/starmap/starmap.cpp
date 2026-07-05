#include<bits/stdc++.h>
#include "starmap.h"
#define raed read
#define Spa putchar(' ')
#define Nxt puts("")
#define Pline puts("------------------------")
namespace FastIO{
    int read_x,read_f,write_top;
    char read_char;
    int write_st[20];
    int read(int &x){
        x=0;
        read_f=1;
        read_char=getchar();
        while(!isdigit(read_char)){
            if(read_char=='-')read_f=-1;
            read_char=getchar();
        }
        while(isdigit(read_char)){
            x=(x<<1)+(x<<3)+(read_char-'0');
            read_char=getchar();
        }
        return x=x*read_f;
    }
    int read(){
        read_x=0;
        read_f=1;
        read_char=getchar();
        while(!isdigit(read_char)){
            if(read_char=='-')read_f=-1;
            read_char=getchar();
        }
        while(isdigit(read_char)){
            read_x=(read_x<<1)+(read_x<<3)+(read_char-'0');
            read_char=getchar();
        }
        return read_x*read_f;
    }
    void write(int x){
        if(x<0)putchar('-'),x=-x;
        do{
            write_st[++write_top]=x%10;
            x/=10;
        }while(x);
        while(write_top)putchar(write_st[write_top--]+'0');
    }
    void tomax(int &x,int y){
        if(x<y)x=y;
        return ;
    }
    void tomin(int &x,int y){
        if(x>y)x=y;
        return ;
    }
}
using namespace FastIO;
using namespace std;
int Type;
bool checkin(int l,int r,int x){
    return l<=x&&x<=r;
}
void init(int type,int t){
    Type=type;
}
namespace Subtask1{
#define pii pair<int,int>
int cnt[505];
set<int>st[505];
struct Node{
    int x,y,z;
}b[200005];
struct Queue{
    priority_queue<pii>q1,q2;
    void clear(){
        while(!q1.empty())q1.pop();
        while(!q2.empty())q2.pop();
    }
    void solve(){
        while(!q1.empty()&&!q2.empty()&&q1.top()==q2.top())
            q1.pop(),q2.pop();
    }
    void push(pii v){
        q1.push(v);
    }
    void pop(pii v){
        q2.push(v);
    }
    pii top(){
        solve();
        return q1.top();
    }
}q;
void solve(int n,int m,int k,int p,vector<int> u,vector<int> v){
    for(int i=1;i<=n;i++){
        cnt[i]=n-1;
        for(int j=1;j<=n;j++)
            st[i].insert(j);
        st[i].erase(i);
    }
    for(int i=0;i<m;i++){
        cnt[u[i]]--;
        st[u[i]].erase(v[i]);
        cnt[v[i]]--;
        st[v[i]].erase(u[i]);
    }
    
    q.clear();
    for(int i=1;i<=n;i++)q.push({cnt[i],i});
    int now=0;
    
    for(int i=1;i<=p;i++){
        if(q.top().first<2)break;
        pii tmp=q.top();
        q.pop(tmp);
        int x=tmp.second,y,z;
        
        y=*st[x].begin();
        st[x].erase(y);
        cnt[x]--;
        
        z=*st[x].begin();
        st[x].erase(z);
        cnt[x]--;

        q.pop({cnt[y],y});
        q.pop({cnt[z],z});

        st[y].erase(x);
        cnt[y]--;
        st[z].erase(x);
        cnt[z]--;

        if(st[y].count(z)){
            st[y].erase(z);
            cnt[y]--;
            st[z].erase(y);
            cnt[z]--;
        }else{
            st[y].insert(z);
            cnt[y]++;
            st[z].insert(y);
            cnt[z]++;
        }

        q.push({cnt[x],x});
        q.push({cnt[y],y});
        q.push({cnt[z],z});
        b[++now]={x,y,z};
        // cout<<x<<' '<<y<<' '<<z<<endl;
        // for(int j=1;j<=n;j++)cout<<cnt[j]<<' ';
        // cout<<endl<<' '<<q.top().;
    }
    int ans=0;
    for(int i=1;i<=n;i++){
        ans+=n-1-cnt[i];
    }
    // cout<<ans<<endl;
    report(ans>>1);
    for(int i=1;i<=now;i++){
        vector<int> s=vector<int>{b[i].x,b[i].y,b[i].z};
        invert(s);
    }
}
#undef pii
}
namespace Subtask2{
bool flag[15][15];
int b[505];
int cnt[1<<8];
int cal(int st,int n){//看一下收益
    int cnt=0;
    for(int i=0;i<n;i++){
        if(!(st&1<<i))continue;
        for(int j=0;j<n;j++){
            if(!(st&1<<j))continue;
            if(flag[i+1][j+1])cnt--;
            else cnt++;
        }
    }
    return cnt/2;
}
void mark(int st,int n){
    for(int i=0;i<n;i++){
        if(!(st&1<<i))continue;
        for(int j=0;j<n;j++){
            if(!(st&1<<j))continue;
            flag[i+1][j+1]^=1;
        }
    }
}
void solve(int n,int m,int k,int p,vector<int> u,vector<int> v){
    memset(flag,0,sizeof(flag));
    for(int i=0;i<m;i++){
        flag[u[i]][v[i]]=1;
        flag[v[i]][u[i]]=1;
    }
    int now=0,ans=m;
    for(int i=1;i<(1<<n);i++)
        cnt[i]=cnt[i>>1]+(i&1);
    for(int i=1;i<=p;i++){
        int mx=-1,mxp=0;
        for(int st=0;st<(1<<n);st++){
            if(cnt[st]!=k)continue;
            int tmp=cal(st,n);
            if(mx<tmp){
                mx=tmp;
                mxp=st;
            }
        }
        if(mx<0)continue;
        ans+=mx;
        mark(mxp,n);
        b[++now]=mxp;
    }
    report(ans);
    for(int i=1;i<=now;i++){
        vector<int>s;
        for(int j=0;j<n;j++)
            if(b[i]&1<<j)s.push_back(j+1);
        invert(s);
    }
}
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    if(checkin(1,2,Type))Subtask2::solve(n,m,k,p,u,v);
    if(checkin(5,7,Type))Subtask1::solve(n,m,k,p,u,v);
}