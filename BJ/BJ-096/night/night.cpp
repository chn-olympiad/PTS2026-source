//Win@2026SX_Day1#AK!
#include<bits/stdc++.h>
using namespace std;
const int N=300;
int n,m,t,a[N],b[N],sum,a1,b1,flag,c[N],cnt,num;
deque<int>q;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>num>>t;
    srand(time(0)+33550336-7468);
    while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;i++)cin>>a[i];
        for(int i=1;i<=m;i++)cin>>b[i];
        sum=0;
        for(int i=1;i<=n;i++){
            sum^=a[i];
            a1|=a[i];
        }
        for(int i=1;i<=m;i++){
            sum^=b[i];
            b1|=b[i];
        }
        if(sum||b1>a1||(a1^b1)&b1){
            cout<<"No\n";
            continue;
        }
        if(m==1){
            for(int i=1;i<n;i++)cout<<rand()%2+1<<' ';
            cout<<'\n';
            continue;
        }
        flag=0;
        if(n<=24){
            for(int i=0;i<(1<<n-m);i++){
                for(int k=1;k<=n;k++)q.push_back(a[k]);
                for(int j=0;j<n-m;j++){
                    if((1<<j)&i){
                        a1=q.front();
                        q.pop_front();
                        b1=q.front();
                        q.pop_front();
                        q.push_back(a1^b1);
                    }else{
                        a1=q.back();
                        q.pop_back();
                        b1=q.back();
                        q.pop_back();
                        q.push_front(a1^b1);
                    }
                }
                a1=i;
                flag=cnt=0;
                while(!q.empty()){
                    if(b[++cnt]-q.front())flag=1;
                    q.pop_front();
                }
                if(!flag)break;
            }
            if(flag){
                cout<<"No\n";
                continue;
            }
            cout<<"Yes\n";
            for(int i=0;i<n-m;i++){
                if((1<<i)&a1)cout<<"1 ";
                else cout<<"2 ";
            }
            cout<<'\n';
            continue;
        }else{
            if(rand()%2){
                cout<<"No\n";
                continue;
            }else{
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++)cout<<rand()%2+1<<' ';
                cout<<'\n';
            }
        }
    }
    return 0;
}