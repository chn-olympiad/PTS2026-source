#include<bits/stdc++.h>
using namespace std;
const int N=310;
int n,m,subid;
int a[N],b[N];
namespace sub1{
bool chk(vector<int> vec){
    deque<int> dq;
    for(int i=1;i<=n;i++) dq.push_back(a[i]);
    for(int i = 0; i < n - m; i++) {
        int op=vec[i];
            if (op == 1) {
                int x = dq.front(); dq.pop_front();
                int y = dq.front(); dq.pop_front();
                dq.push_back(x ^ y);
            } else if (op == 2) {
                int x = dq.back(); dq.pop_back();
                int y = dq.back(); dq.pop_back();
                dq.push_front(x ^ y);
            }
        }
        if (dq.size() != m) {
            return 0;
        } else {
            for (int i = 0; i < m; i++) {
                if (dq[i] != b[i+1]) {
                    return 0;
                }
            }return 1;
        }
}
void main(){
    int U=(1<<(n-m))-1;
    for(int i=0;i<=U;i++){
        vector<int> vec;
        for(int j=0;j<n-m;j++){
            if((i>>j)&1) vec.push_back(1);
            else vec.push_back(2);
        }
        if(chk(vec)){
            cout<<"Yes\n";
            for(auto ed:vec) cout<<ed<<' ';cout<<'\n';
            return ;
        }
    }cout<<"No\n";
}
}
namespace sub2{
void main(){
    int sum=0;
    for(int i=1;i<=n;i++)sum^=a[i];
    if(sum==b[1]){
        cout<<"Yes\n";
        for(int i=1;i<=n-m;i++){
            cout<<1<<' ';
        }cout<<'\n';
    }else{
        cout<<"No\n";
    }
}
}
namespace sub3{
int c[N];
int f[N][N][2],pre[N][N][2];
void main(){
    c[0]=0;
    for(int i=1;i<=n;i++) c[i]=c[i-1]^a[i];
    memset(f,0,sizeof(f));
    f[0][0][1]=1;
    for(int i=1;i<=m;i++){
        for(int j=1;j<=n;j++){
            for(int k=j;k>=1;k-=3){
                if((c[j]^c[k-1])==b[i]){
                    if(j==k){
                        if(f[i-1][k-1][1]){
                            f[i][j][1]=1;pre[i][j][1]=k;
                        }
                    }else{
                        if(f[i-1][k-1][1]){
                            f[i][j][0]=1;pre[i][j][0]=k;
                        }
                        if(f[i-1][k-1][0]){
                            f[i][j][0]=1;pre[i][j][0]=-k;
                        }
                    }  
                }
            }
        }
    }
    if(!f[m][n][0]&&!f[m][n][1]){
        cout<<"No\n";
    }else{
        cout<<"Yes\n";
        int x=n,y=0;if(f[m][n][1]) y=1;
        int cnt=0;vector<int> vec;
        for(int i=m;i>=1;i--){
            int v=pre[i][x][y];
            int nx=abs(v)-1,ny=(v>0)?1:0;
            int len=x-nx;
            if(len!=1){
                for(int j=1;j<=(len-4)/3;j++){
                    vec.push_back(2);
                    vec.push_back(2);
                    vec.push_back(1);
                }vec.push_back(2);vec.push_back(2);cnt++;
            }
            x=nx,y=ny;
        }
        for(int i=1;i<=cnt;i++) vec.push_back(1);
        for(auto ed:vec) cout<<ed<<' ';cout<<'\n';
    }
}
}
namespace sub4{
int c[N];
void main(){
    c[0]=0;
    for(int i=1;i<=n;i++) c[i]=c[i-1]^a[i];
    vector<int> vec;
    for(int i=1;i<=n;i++){
        for(int j=i;j<=n;j++){
            int len=j-i+1;
            if(len%3==0) continue;
            int len2=(i-1)-(n-j);
            len2=(len2%3+3)%3;len%=3;
            if(len2%3==0) continue;
            if(len==len2){
                if((c[j]^c[i-1])==b[2]&&c[n]==(b[1]^b[2])){
                    cout<<"Yes\n";
                    int a=i-1,b=n-j;
                    while(a>=2||b>=2){
                        if(a>=2){
                            vec.push_back(1);a-=2,b++;
                        }else if(b>=2){
                            vec.push_back(2);b-=2;a++;
                        }
                    }
                    a=j-i+1,b=0;if(len2==1) swap(a,b);
                    while(a>=2||b>=2){
                        if(a>=2){
                            vec.push_back(1);a-=2,b++;
                        }else if(b>=2){
                            vec.push_back(2);b-=2;a++;
                        }
                    }
                    for(auto ed:vec) cout<<ed<<' ';cout<<'\n';
                    return ;
                }
            }else{
                if((c[j]^c[i-1])==b[1]&&c[n]==(b[1]^b[2])){
                    cout<<"Yes\n";
                    int a=i-1,b=n-j;
                    while(a>=2||b>=2){
                        if(a>=2){
                            vec.push_back(1);a-=2,b++;
                        }else if(b>=2){
                            vec.push_back(2);b-=2;a++;
                        }
                    }
                    a=j-i+1,b=0;if(len2==1) swap(a,b);
                    while(a>=2||b>=2){
                        if(a>=2){
                            vec.push_back(1);a-=2,b++;
                        }else if(b>=2){
                            vec.push_back(2);b-=2;a++;
                        }
                    }
                    for(auto ed:vec) cout<<ed<<' ';cout<<'\n';
                    return ;
                }
            }
        }
    }cout<<"No\n";
}
}
void slv(){
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<=m;i++) cin>>b[i];
    if(subid<=2){
        sub1::main();
    }else if(subid==3){
        sub2::main();
    }else if(subid>=7&&subid<=11){
        sub3::main();
    }else if(subid<=6){
        sub4::main();
    }else{
        sub1::main();
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int t;cin>>subid>>t;
    while(t--) slv();
    return 0;
}