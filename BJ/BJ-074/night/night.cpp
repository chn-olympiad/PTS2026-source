#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,t,n,m,sum[255];
bool pd;
vector<int> a,b,ans;
void dfs(){
    if(a.size()==m){
        if(a==b)pd=1;
        return;
    }
    vector<int> tmp=a;

    ans.push_back(1);
    a.push_back(a[0]^a[1]);
    a.erase(a.begin()),a.erase(a.begin());
    dfs();

    if(pd)return;
    a=tmp;
    ans.erase(--ans.end());

    ans.push_back(2);
    a.insert(a.begin(),a[a.size()-1]^a[a.size()-2]);
    a.erase(--a.end()),a.erase(--a.end());
    dfs();

    if(pd)return;
    a=tmp;
    ans.erase(--ans.end());
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cin>>c>>t;
    while(t--){
        cin>>n>>m;
        int s1=0,s2=0;
        for(int i=1;i<=n;i++){
            int x;
            cin>>x;
            a.push_back(x);
            s1^=x;
        }
        for(int i=1;i<=m;i++){
            int x;
            cin>>x;
            b.push_back(x);
            s2^=x;
        }
        if(s1!=s2)cout<<"No\n";
        else if(c<=2){
            pd=0;
            ans.clear();
            dfs();
            if(pd){
                cout<<"Yes\n";
                for(int i=0;i<ans.size();i++)cout<<ans[i]<<" ";
                cout<<"\n";
            }
            else cout<<"No\n";
        }
        else{
           if(m==1){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++)cout<<1<<" ";
                cout<<"\n";
           }
           else if(m==2){
                sum[0]=a[0];
                for(int i=1;i<n;i++)sum[i]=sum[i-1]^a[i];
                bool pd=0;
                for(int i=0;i<n;i++){
                    if(pd)break;
                    for(int j=i;j<n;j++){
                        int tmp;
                        if(i==0)tmp=sum[j];
                        else tmp=sum[j]^sum[i-1];
                        if(tmp==b[0]||tmp==b[1]){
                            pd=1;
                            break;
                        }
                    }
                }
                if(pd){
                    cout<<"Yes\n";
                    for(int i=1;i<=n-m;i++)cout<<1<<" ";
                    cout<<"\n";
                }
                else cout<<"No\n";
           }
           else{
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++)cout<<1<<"  ";
                cout<<"\n";
           }
        }
        a.clear(),b.clear();
    }
    return 0;
}
