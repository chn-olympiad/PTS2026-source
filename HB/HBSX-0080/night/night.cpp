#include<bits/stdc++.h>
using namespace std;
const int N=5005;
int c,T,n,m,a[N],b[N];
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>T;
    while(T--){
        cin>>n>>m;
        for(int i=1;i<=n;i++)cin>>a[i];
        for(int i=1;i<=m;i++)cin>>b[i];
        vector<int> ans;
        bool flag=false;
        for(int state=0;state<(1<<(n-m));state++){
            deque<int> pq;while(pq.size())pq.pop_back();
            for(int i=1;i<=n;i++)pq.push_back(a[i]);
            int tmp=state;ans.clear();
            for(int i=1;i<=n-m;i++){
                if(tmp&1)ans.push_back(2);
                else ans.push_back(1);
                tmp>>=1;
            }
            for(int cz:ans){
                if(cz==2){
                    int p1=pq.back();pq.pop_back();
                    int p2=pq.back();pq.pop_back();
                    pq.push_front(p1^p2);
                }else{
                    int t1=pq.front();pq.pop_front();
                    int t2=pq.front();pq.pop_front();
                    pq.push_back(t1^t2);
                }
            }
            bool success=true;
            for(int i=1;i<=n;i++){
                if(pq.front()!=b[i])success=false;
                pq.pop_front();
            }
            if(success){
                flag=true;
                cout<<"Yes\n";
                for(int cz:ans)cout<<cz<<' ';
                cout<<'\n';
                break;
            }
        }
        if(!flag)cout<<"No\n";
    }
    return 0;
}