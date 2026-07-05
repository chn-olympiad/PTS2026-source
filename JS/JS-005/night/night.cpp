#include<bits/stdc++.h>
using namespace std;
#define endl '\n'
int caso,cas,n,m,a[255],b[1255],pre[255];
bool ok[255][255],lst[255][255],tk[255];
bool f[255][255];
int flst[255][255];
unordered_map<int,int> plst;
void solve1(){
    int xx=0;
    for(int i=1;i<=n;i++)xx^=a[i];
    if(xx==b[1]){
        cout<<"Yes\n";
        for(int i=1;i<n;i++)cout<<1<<' ';
        cout<<endl;
    }else cout<<"No\n";
}
void print(int x,int y,bool typ){
    if(x+y==1)return ;
    // cerr<<x<<' '<<y<<' '<<typ<<endl;
    // if(!ok[x][y])exit(0);
    assert(ok[x][y]);
    cout<<(lst[x][y]^typ)+1<<' ';
    if(lst[x][y])print(x-2,y+1,typ);
    else print(x+1,y-2,typ);
}
void solve2(){
    int xx=0;
    for(int i=1;i<=n;i++)xx^=a[i];
    if(xx!=(b[1]^b[2]))return cout<<"No\n",void();
    for(int i=1;i<=n;i++)pre[i]=pre[i-1]^a[i];
    // cerr<<a[1]<<' '<<a[2]<<' '<<b[1]<<' '<<b[2]<<endl;
    for(int i=0;i<n;i++)
        for(int j=0;i+j<n;j++){
            int x=pre[i]^pre[n]^pre[n-j];
            if(ok[j][i]&&ok[0][n-i-j]&&x==b[1]){
                cout<<"Yes\n";
                print(j,i,0);
                print(0,n-i-j,1);
                cout<<endl;
                return ;
            }
        }
    for(int i=0;i<n;i++)
        for(int j=0;i+j<n;j++){
            int x=pre[i]^pre[n]^pre[n-j];
            if(ok[i][j]&&ok[n-i-j][0]&&x==b[1]){
                cout<<"Yes\n";
                print(i,j,1);
                print(n-i-j,0,1);
                cout<<endl;
                return ;
            }
        }
    for(int i=0;i<n;i++)
        for(int j=0;i+j<n;j++){
            int x=pre[i]^pre[n]^pre[n-j];
            if(ok[j][i]&&ok[n-i-j][0]&&x==b[2]){
                cout<<"Yes\n";
                print(j,i,0);
                print(n-i-j,0,0);
                cout<<endl;
                return ;
            }
        }
    for(int i=0;i<n;i++)
        for(int j=0;i+j<n;j++){
            int x=pre[i]^pre[n]^pre[n-j];
            if(ok[i][j]&&ok[0][n-i-j]&&x==b[2]){
                cout<<"Yes\n";
                print(i,j,1);
                print(0,n-i-j,0);
                cout<<endl;
                return ;
            }
        }
    cout<<"No\n";
}
bool FFL=0;
void printx(int x,int y,int typ,bool t2){
    if(!y)FFL=1;
    if(x+y==1)return ;
    assert(ok[x][y]);
    if(FFL==t2)cout<<(lst[x][y]^typ)+1<<' ';
    if(lst[x][y])printx(x-2,y+1,typ,t2);
    else printx(x+1,y-2,typ,t2);
}
void print2(int x,int y,bool typ){
    if(x==m+1){
        if(!typ)print(n-y+1,1,0);
        return ;
    }
    if(!typ){
        print2(x+1,flst[x][y]+1,typ);
        FFL=0;
        printx(0,flst[x][y]-y+1,1,typ);
    }else{
        FFL=0;
        printx(0,flst[x][y]-y+1,1,typ);
        print2(x+1,flst[x][y]+1,typ);
    }
}
void solve3(){
    for(int i=1;i<=n;i++)pre[i]=pre[i-1]^a[i];
    memset(f,0,sizeof(f));
    memset(flst,0,sizeof(flst));
    for(int i=n+1;i>3;i--)
        if((pre[n]^pre[i-1])==0&&ok[n-i+1][1])
            f[m+1][i]=1;
    for(int i=m;i>3;i--)
        for(int j=n;j>3;j--)
            for(int x=j;x<=n;x++)if((pre[x]^pre[j-1])==b[i]&&f[i+1][x+1]&&ok[0][x-j+1]){
                f[i][j]=1,flst[i][j]=x;
                break;
            }
    for(int i=4;i<=n+1;i++)if(f[4][i]&&(pre[i-1]^pre[3])==0&&ok[0][i-3]){
        cout<<"Yes\n";
        print2(4,i,0);
        print(0,i-3,1);
        print2(4,i,1);
        cout<<endl;
        return ;
    }
    cout<<"No\n";
}
deque<int> q;
int res;
void dfs(int msk){
    if((int)q.size()==m){
        auto it=q.begin();
        bool fl=0;
        for(int i=1;i<=m;i++){
            if((*it)!=b[i]){fl=1;break;}
            ++it;
        }
        if(!fl)res=msk;
        return ;
    }
    {
        int x=q.front();q.pop_front();
        int y=q.front();q.pop_front();
        q.push_back(x^y);
        dfs(msk<<1);
        if(res>=0)return ;
        q.pop_back();
        q.push_front(y);
        q.push_front(x);
    }
    {
        int x=q.back();q.pop_back();
        int y=q.back();q.pop_back();
        q.push_front(x^y);
        dfs(msk<<1|1);
        if(res>=0)return ;
        q.pop_front();
        q.push_back(y);
        q.push_back(x);
    }
}
void printm(int msk,int x){
    if(!x)return ;
    printm(msk>>1,x-1);
    cout<<(msk&1)+1<<' ';
}
void solve4(){
    while(!q.empty())q.pop_back();
    res=-1;
    for(int i=1;i<=n;i++)q.push_back(a[i]);
    dfs(0);
    if(res<0)cout<<"No\n";
    else {
        cout<<"Yes\n";
        printm(res,n-m);
        cout<<endl;
    }
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
    cin>>caso>>cas;
    ok[0][1]=1;
    for(int sum=0;sum<=250;sum++)
        for(int r=0;r<=sum;r++){
            int l=sum-r;
            if(l>1&&ok[l-2][r+1])ok[l][r]=1,lst[l][r]=1;
            if(r>1&&ok[l+1][r-2])ok[l][r]=1,lst[l][r]=0;
        }
    while(cas--){
        cin>>n>>m;
        for(int i=1;i<=n;i++)cin>>a[i];
        for(int i=1;i<=m;i++)cin>>b[i];
        if(m==1)solve1();
        else if(m==2)solve2();
        else if(caso>=7&&caso<=11)solve3();
        else if(n<=16)solve4();
    }
	return 0;
}