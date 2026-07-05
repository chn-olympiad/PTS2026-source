#include<bits/stdc++.h>
using namespace std;
const int N = 1e5+5;
int T,id,n,m,a[N],b[N];
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>id>>T;
    while(T--){
        cin>>n>>m; int ok = 0;
        for(int i = 1; i<=n; i++) cin>>a[i];
        for(int i = 1; i<=m; i++) cin>>b[i];
        if(id!=3){
            const int maxn = (1<<(n-m))-1;
            for(int i = 0; i<=maxn; i++){
                deque<int>q;
                for(int j = 1; j<=n; j++) q.push_back(a[j]);
                for(int j = 1; j<=n-m; j++){
                    if(i&(1<<(j-1))){
                        int x = q.back(); q.pop_back();
                        int y = q.back(); q.pop_back();
                        q.push_front(x^y);
                    } else{
                        int x = q.front(); q.pop_front();
                        int y = q.front(); q.pop_front();
                        q.push_back(x^y);
                    }
                }
                int flag = 1;
                for(int j = 1; j<=m; j++){
                    if(q.front()!=b[j]) {
                        flag = 0; break;
                    }
                    q.pop_front();
                }
                if(flag==1){
                    cout<<"Yes"<<"\n";
                    for(int j = 1; j<=n-m; j++){
                        if(i&(1<<(j-1))) cout<<2<<" ";
                        else cout<<1<<" ";
                    }
                    cout<<"\n";
                    ok = 1; break;
                }
            }
            if(ok==0) cout<<"No"<<"\n";
        } else{
            int sum = 0;
            for(int i = 1; i<=n; i++) sum^=a[i];
            if(sum==b[1]) {
                cout<<"Yes"<<"\n";
                for(int i = 1; i<=n-m; i++) cout<<1<<" ";
                cout<<"\n";
            } else cout<<"No"<<"\n";
        }
    }
    return 0;
}
