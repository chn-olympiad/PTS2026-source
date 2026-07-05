#include<bits/stdc++.h>
using namespace std;

int C,T;

int n,m;
vector<int>a,b;
int s[260];

deque<int>dq;
vector<int>stk;
bool ans=0;
void dfs(int stp){
    if(stp==n-m){
        deque<int>tmp=dq;
        for(int i=0;i<m;++i){
            if(tmp.front()!=b[i]){
                return ;
            }
            tmp.pop_front();
        }
        ans=1;
        return ;
    }
    int a=dq.front();dq.pop_front();
    int b=dq.front();dq.pop_front();
    dq.push_back(a^b);
    stk.push_back(1);
    dfs(stp+1);
    if(ans)return ;
    stk.pop_back();
    dq.pop_back();
    dq.push_front(b),dq.push_front(a);
    a=dq.back();dq.pop_back();
    b=dq.back();dq.pop_back();
    dq.push_front(a^b);
    stk.push_back(2);
    dfs(stp+1);
    if(ans)return ;
    stk.pop_back();
    dq.pop_front();
    dq.push_back(b),dq.push_back(a);
}

void clear(){
    ans=0;
    dq.clear();
    stk.clear();
    a.clear(),b.clear();
}

void solve(){
    cin>>n>>m;
    int p,q;
    p=q=0;
    for(int i=1,t;i<=n;++i){
        cin>>t;
        a.push_back(t);
        p^=t;
    }
    for(int i=1,t;i<=m;++i){
        cin>>t;
        b.push_back(t);
        q^=t;
    }
    if(p!=q){
        cout<<"No\n";
        return ;
    }
    if(C<=2){
        for(int i=0;i<n;++i){
            dq.push_back(a[i]);
        }
        dfs(0);
        if(ans){
            cout<<"Yes\n";
            for(int i:stk){
                cout<<i<<' ';
            }
            cout<<"\n";
        }
        else{
            cout<<"No\n";
        }
        return ;
    }
    if(C==3){
        if(p==b[0]){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;++i){
                cout<<"1 ";
            }
            cout<<"\n";
        }
        else{
            cout<<"No\n";
        }
        return ;
    }
    if(C<=6){
        for(int i=1;i<=n;++i){
            s[i]=s[i-1]^a[i-1];
        }
        for(int i=1;i<=n;++i){
            for(int j=i;j<=n;j+=3){
                int rgs=s[j]^s[i-1];
                if(rgs==b[0]||rgs==b[1]){
                    int x=i-1,y=n-j;
                    if((x+y)%2==0){
                        continue;
                    }
                    vector<int>ans,ans2;
                    while(x+y>1){
                        if(x==1&&y==1){
                            break;
                        }
                        while(x>=2){
                            x-=2;
                            y+=1;
                            ans.push_back(1);
                        }
                        while(y>=2){
                            y-=2;
                            x+=1;
                            ans.push_back(2);
                        }
                    }
                    if(x==1&&y==1){
                        continue;
                    }
                    if(x==1&&rgs==b[1]){
                        int x=0,y=j-i+1;
                        while(y>1){
                            while(y>=2){
                                y-=2;x+=1;
                                ans2.push_back(2);
                            }
                            while(x>=2){
                                x-=2;y+=1;
                                ans2.push_back(1);
                            }
                        }
                        cout<<"Yes\n";
                        for(int i:ans){
                            cout<<i<<' ';
                        }
                        for(int i:ans2){
                            cout<<i<<' ';
                        }
                        cout<<"\n";
                        return ;
                    }
                    if(y==1&&rgs==b[0]){
                        int x=j-i+1,y=0;
                        while(x>1){
                            while(x>=2){
                                x-=2;y+=1;
                                ans2.push_back(1);
                            }
                            while(y>=2){
                                y-=2;x+=1;
                                ans2.push_back(2);
                            }
                        }
                        cout<<"Yes\n";
                        for(int i:ans){
                            cout<<i<<' ';
                        }
                        for(int i:ans2){
                            cout<<i<<' ';
                        }
                        cout<<"\n";
                        return ;
                    }
                }
            }
        }
        cout<<"No\n";
        return ;
    }
}

signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cin>>C>>T;
    while(T--){
        clear();
        solve();
    }
}