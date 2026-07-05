#include <bits/stdc++.h>
using namespace std;
const int N=205,M=3005;

int n,m,a[N];
int gl[N][2],gr[N][2],gw[N][2],gt[N][2];
// < > <= goto
void read(){
    cin>>n>>m;
    string s;
    cin>>s;
    for(int i=1;i<=n;i++) a[i]=(s[i-1]=='1');
}
void build(){
    for(int i=0;i<=n;i++) for(int c=0;c<=1;c++){
        gl[i][c]=gr[i][c]=gw[i][c]=0;
        gt[i][c]=0;
        for(int j=1;j<=i+1;j++){
            int fl=1;
            for(int k=j;k<=i;k++) if(a[k]!=a[k-j+1]) fl=0;
            if(fl==0) continue;
            if(i==n && j==1){
                gr[i][c]++;
                continue;
            }
            if(a[i-j+2]==c){
                gw[i][c]+=(i-j+2<n);
                if(gt[i][c]==0) gt[i][c]=i-j+2;
            }
            if(a[i-j+2]>c) gl[i][c]++,gw[i][c]++;
            if(a[i-j+2]<c) gr[i][c]++;
        }
    }
}
struct node{
    int i,j,k,o;
    node(int _i=0,int _j=0,int _k=0,int _o=0){
        i=_i,j=_j,k=_k,o=_o;
    }
};
int prex[N][M][80][2];
bool prec[N][M][80][2],preo[N][M][80][2];
vector<node> que;
mt19937 rnd('g'+'s'+'w');
void work(){
    for(int i=0;i<=n;i++) for(int j=0;j<=m;j++) for(int k=0;k<80;k++){
        prex[i][j][k][0]=prex[i][j][k][1]=-1;
    }
    int hd=0; que.clear();
    que.push_back(node(0,0,0,0));
    // for(int i=0;i<=n;i++) for(int c=0;c<=1;c++){
    //     cout<<gt[i][c]<<' '<<gl[i][c]<<' '<<gr[i][c]<<' '<<gw[i][c]<<'\n';
    // }
    while(hd<que.size()){
        node p=que[hd++];
        int x=p.i;
        // cout<<p.i<<' '<<p.j<<' '<<p.k<<' '<<p.o<<'\n';
        if(p.j==m && p.o==1){
            vector<int> ans;
            while(p.i!=0 || p.j!=0 || p.k!=0 || p.o!=0){
                int x=prex[p.i][p.j][p.k][p.o],c=prec[p.i][p.j][p.k][p.o];
                int k=p.k-gl[x][c];
                ans.push_back(c);
                p=node(x,p.j-gw[x][c]-k,k,preo[p.i][p.j][p.k][p.o]);
            }
            for(int i=(int)(ans.size())-1;i>=0;i--) cout<<ans[i];
            cout<<'\n';
            return ;
        }
        for(int c=0;c<=1;c++){
            int y=gt[x][c],j=p.j+p.k+gw[x][c];
            int k=p.k+gl[x][c],o=(p.o | (y==n));
            if(j<=m && k<80 && prex[y][j][k][o]==-1){
                prex[y][j][k][o]=x;
                prec[y][j][k][o]=c;
                preo[y][j][k][o]=p.o;
                que.push_back(node(y,j,k,o));
            }
        }
    }
    cout<<"Impossible\n";
}
int main(){
    ios::sync_with_stdio(false);
    std::cin.tie(0);
    std::cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int tid,T=1;
    cin>>tid>>T;
    while(T--){
        read();
        build();
        work();
    }
    cerr<<1.0*clock()/CLOCKS_PER_SEC<<'\n';
    return 0;
}