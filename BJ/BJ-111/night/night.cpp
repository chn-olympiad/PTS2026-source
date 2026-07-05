#include <iostream>
#include <cstdlib>
#include <queue>
#include <unordered_map>
using namespace std;

const int N=255;

int n,m;
int a[N],b[N];
int op[N],cop[N];
bool flag;
deque<int> sdq;
unordered_map<int,int> ump;

void dfs(int c){
    if(flag) return ;
    if(c>n-m){
        deque<int> dq=sdq;
        for(int i=1;i<=n-m;++i){
            if(cop[i]==1){
                int u=dq.front();
                dq.pop_front();
                int v=dq.front();
                dq.pop_front();
                dq.push_back(u^v);
            }else{
                int u=dq.back();
                dq.pop_back();
                int v=dq.back();
                dq.pop_back();
                dq.push_front(u^v);
            }
        }for(int i=1;i<=m;++i){
            if(dq.front()!=b[i]){
                return ;
            }dq.pop_front();
        }flag=true;
        for(int i=1;i<=n-m;++i) op[i]=cop[i];
        return ;
    }cop[c]=1;
    dfs(c+1);
    cop[c]=2;
    dfs(c+1);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    //freopen("night/night2.in","r",stdin);
    //freopen("night/night2.out","w",stdout);

    int c,t;
    cin>>c>>t;
    //c=0;t=1000;
    while(t--){
        cin>>n>>m;
        //n=16;m=2;
        flag=false;
        sdq.clear();
        for(int i=1;i<=n;++i){
            cin>>a[i];
            //a[i]=rand();
            sdq.push_back(a[i]);
        }for(int i=1;i<=m;++i){
            cin>>b[i];
            //b[i]=rand();
        }
        if(m==1){
            int axor=0;
            for(int i=1;i<=n;++i) axor^=a[i];
            if(axor==b[1]){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;++i){
                    cout<<"1 ";
                }cout<<'\n';
            }else{
                cout<<"No\n";
            }
        }else if(n<=16){
            dfs(1);
            if(flag){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;++i){
                    cout<<op[i]<<' ';
                }cout<<'\n';
            }else{
                cout<<"No\n";
            }
        }else if(m==2){
            if(n==2){
                if(a[1]==b[1] && a[2]==b[2]){
                    cout<<"Yes\n\n";
                }else{
                    cout<<"No\n";
                }continue;
            }cout<<"No\n";
            /*
            ump.clear();
            int axor=0;ump[axor]=1;
            bool flag=false;
            for(int i=1;i<=n;++i){
                axor^=a[i];
                if(ump[axor^b[1]]){
                    flag=true;
                    cout<<"Yes\n";

                    break;
                }else if(ump[axor^b[2]]){
                    flag=true;
                    ;
                    break;
                }
                ump[axor]=i+1;
            }if(!flag){
                cout<<"No\n";
            }
            */
        }
    }
    return 0;
}
