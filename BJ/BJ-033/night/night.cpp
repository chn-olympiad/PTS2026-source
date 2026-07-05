#include<bits/stdc++.h>
using namespace std;
int a[255],b[255];
int ans[255];
bool ok=0;
int n,m;
void dfs(deque<int> q,int x){
    /*for(int i=1;i<x;i++)cout<<ans[i]<<" ";
    cout<<endl;
    for(int i=1;i<=q.size();i++){
        cout<<q.front()<<" ";
        q.push_back(q.front());
        q.pop_front();
    }
    cout<<endl;*/
    if(x>n-m){
        for(int i=1;i<=m;i++){
            if(q.front()!=b[i])return;
            q.pop_front();
        }
        ok=1;
        return;
    }
    deque<int> q2=q;
    int u,v;
    ans[x]=1;
    u=q2.front();
    q2.pop_front();
    v=q2.front();
    q2.pop_front();
    q2.push_back(u^v);
    dfs(q2,x+1);
    if(ok)return;
    q2=q;
    ans[x]=2;
    u=q2.back();
    q2.pop_back();
    v=q2.back();
    q2.pop_back();
    q2.push_front(u^v);
    dfs(q2,x+1);
    if(ok)return;
    return;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int C,T;
    cin>>C>>T;
    while(T--){
        ok=0;
        memset(ans,0,sizeof(ans));
        cin>>n>>m;
        for(int i=1;i<=n;i++){
            cin>>a[i];
        }
        for(int i=1;i<=m;i++){
            cin>>b[i];
        }
        if(n<=16){
            deque<int> q;
            for(int i=1;i<=n;i++)q.push_back(a[i]);
            dfs(q,1);
            if(ok){
                cout<<"Yes"<<endl;
                for(int i=1;i<=n-m;i++)cout<<ans[i]<<" ";
                cout<<endl;
            }else{
                cout<<"No"<<endl;
            }
            continue;
        }
        if(m==1){
            for(int i=2;i<=n;i++){
                a[i]^=a[i-1];
            }
            if(a[n]==b[1]){
                cout<<"Yes"<<endl;
                for(int i=1;i<=n-1;i++)cout<<"1 ";
                cout<<endl;
            }else cout<<"No"<<endl;
            continue;
        }
        if(m==2){
            int yhs=0;
            for(int i=1;i<=n;i++){
                yhs=(a[i]^yhs);
            }
          //  cout<<(b[1]^b[2])<<" "<<yhs<<endl;
            if(yhs!=(b[1]^b[2])){
                cout<<"No"<<endl;
                continue;
            }
            bool ok=0;
            for(int l=1;l<=n;l++){
                int sum=0;
                for(int r=l;r<=n;r++){
                    int ins_lft=1;
                    sum=(a[r]^sum);
                 //   cout<<l<<" "<<r<<endl;
                    if((r-l+1)%3==0)continue;
                    if((r-l+1)%3==2)ins_lft^=1;
                    int ll=l-1,rr=n-r,tt=n;
                    while((ll+rr!=1)&&(tt--)){
                        while(ll>=2){
                            ll-=2;
                            rr++;
                        }
                        while(rr>=2){
                            rr-=2;
                            ll++;
                        }
                    }
                    if(ll+rr!=1)continue;
                    if(ll!=0)ins_lft^=1;
                    if(ins_lft==0&&sum!=b[2])continue;
                    if(ins_lft==1&&sum!=b[1])continue;
                    ok=1;
                    cout<<"Yes"<<endl;
                    ll=l-1,rr=n-r;
                    while(ll+rr!=1){
                        while(ll>=2){
                            ll-=2;
                            rr++;
                            cout<<"1 ";
                        }
                        while(rr>=2){
                            rr-=2;
                            ll++;
                            cout<<"2 ";
                        }
                    }
                    if(ll==0){
                        ll=r-l+1;
                        rr=0;
                        while(ll+rr!=1){
                            while(ll>=2){
                                ll-=2;
                                rr++;
                                cout<<"1 ";
                            }
                            while(rr>=2){
                                rr-=2;
                                ll++;
                                cout<<"2 ";
                            }
                        }
                    }else{
                        rr=r-l+1;
                        ll=0;
                        while(ll+rr!=1){
                            while(ll>=2){
                                ll-=2;
                                rr++;
                                cout<<"1 ";
                            }
                            while(rr>=2){
                                rr-=2;
                                ll++;
                                cout<<"2 ";
                            }
                        }
                    }
                    cout<<endl;
                    break;
                }
                if(ok)break;
            }
            if(!ok){
                cout<<"No"<<endl;
            }
            continue;
        }
    }
    return 0;
}
