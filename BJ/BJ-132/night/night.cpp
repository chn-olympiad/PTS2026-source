#include<iostream>
#include<deque>
using namespace std;

const int maxn=500+10;
int tc,T,n,m,ai[maxn],bi[maxn];
deque<int> trace,cur;

bool dfs(){
    if(cur.size()==m){
        bool flag=false;
        for(int i=1;i<=m;i++)if(cur[i-1]!=bi[i])flag=true;
        if(!flag)return true;
        return false;
    }
    int x=cur[0],y=cur[1]; cur.push_back(x^y); cur.pop_front(); cur.pop_front();
    trace.push_back(1);
    if(dfs())return true;
    trace.pop_back(); cur.push_front(y);  cur.push_front(x); cur.pop_back();
    x=cur[cur.size()-1]; y=cur[cur.size()-2]; cur.pop_back(); cur.pop_back(); cur.push_front(x^y);
    trace.push_back(2);
    if(dfs())return true;
    trace.pop_back(); cur.pop_front();  cur.push_back(y); cur.push_back(x);
    return false;
}

int main(){
     freopen("night.in", "r", stdin);
     freopen("night.out", "w", stdout);
     cin>>tc>>T;
     while(T--){
         cin>>n>>m; int xorsum=0;
         for(int i=1;i<=n;i++)cin>>ai[i],xorsum^=ai[i];
         for(int i=1;i<=m;i++)cin>>bi[i],xorsum^=bi[i];
         if(xorsum||n<m){
             cout<<"No"<<endl;
             continue;
         }
         if(n>16||m==1){
             cout<<"Yes"<<endl;
             for(int i=1;i<=n-m;i++)cout<<"1 ";
             cout<<endl;
             continue;
         }
         while(cur.size())cur.pop_front();
         for(int i=1;i<=n;i++)cur.push_back(ai[i]);
         if(dfs()){
             cout<<"Yes"<<endl;
             while(trace.size())cout<<trace.front()<<' ',trace.pop_front();
             cout<<endl;
         }else cout<<"No"<<endl;
     }
}