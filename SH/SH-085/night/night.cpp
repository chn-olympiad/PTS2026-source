#include<bits/stdc++.h>
using namespace std;
const int N=259;
int T,n,m,c1,a[N],b[N],c[N],x[N];
deque<int> dq;
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>c1>>T;
    while(T--){
        cin>>n>>m;
        int ans=0,ans2=0;
        for(int i=1;i<=n;i++) cin>>a[i],ans^=a[i];
        for(int i=1;i<=m;i++) cin>>b[i],ans2^=b[i];
        if(c1==3){
            if(ans==b[1]){
                cout<<"Yes"<<endl;
                for(int i=1;i<=n-1;i++) cout<<1<<' ';
                cout<<endl;
            }
            else cout<<"No"<<endl;
        }
        else if(c1<=2){
            int ok=0;
            for(int i=0;i<(1<<(n-m));i++){
                for(int j=1;j<=n-m;j++) c[j]=(i>>(n-m-j))&1;
                for(int j=1;j<=n;j++) dq.push_back(a[j]);
                for(int j=1;j<=n-m;j++){
                    if(c[j]==0){
                        int x=dq.front();dq.pop_front();
                        int y=dq.front();dq.pop_front();
                        dq.push_back(x^y);
                    }
                    else{
                        int x=dq.back();dq.pop_back();
                        int y=dq.back();dq.pop_back();
                        dq.push_front(x^y);
                    }
                }
                int k=0;
                while(!dq.empty()) x[++k]=dq.front(),dq.pop_front();
                int flag=1;
                for(int i=1;i<=k;i++)
                    if(x[i]!=b[i]){
                        flag=0;
                        break;
                    }
                if(flag==0) continue;
                cout<<"Yes"<<endl;
                ok=1;
                for(int j=1;j<=n-m;j++) cout<<c[j]+1<<' ';
                cout<<endl;
                break;
            }
            if(!ok) cout<<"No"<<endl;
        }
        else{
            cout<<(ans==ans2?"Yes":"No")<<endl;
            if(ans==ans2){
                for(int i=1;i<=n-m;i++) cout<<1<<' ';
				cout<<endl;
			}
        }
    }
    return 0;
}
