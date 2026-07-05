#include<bits/stdc++.h>
using namespace std;
struct node{int x,y;}f[2005][2];
int c,t,n,k,ans;
string s;
bool check(int x,int y){
    int a[y+2];
    memset(a,0,sizeof(a));
    int z=y-1;
    while(z>=0){
        a[z]=x%2;
        x/=2;
        z--;
    }
    for(int i=0;i<y;i++){
        bool flag=true;
        for(int j=i;j<i+n;j++){
            if(a[j]!=s[j-i]-'0'){
                flag=false; break;
            }
        }
        if(flag==true) break;
        if(i+n==y) return false;
    }
    int sum=0;
    for(int i=0;i<y;i++){
        bool flag=false;
        for(int j=i;j<y;j++){
            if(j>i+n-1){
                if(flag) sum+=(y-1)-j+1;
                break;
            }
            if(!flag&&a[j]>s[j-i]-'0') break;
            if(a[j]<s[j-i]-'0') flag=true;
            if(flag||j<i+n-1) sum++;
        }
    }
    return (sum==k);
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    if(c>=1&&c<=3){
        while(t--){
            cin>>n>>k;
            cin>>s;
            queue<pair<int,int> >q;
            q.push({0,1}); q.push({1,1});
            while(!q.empty()){
                int u=q.front().first,v=q.front().second; q.pop();
                if(v==16){
                    cout<<"Impossible"<<endl; break;
                }
                if(check(u,v)){
                    int b[v+2];
                    memset(b,0,sizeof(b));
                    int w=v-1;
                    while(w>=0){
                        b[w]=u%2;
                        u/=2;
                        w--;
                    }
                    for(int i=0;i<v;i++) cout<<b[i];
                    cout<<endl;
                    break;
                }
                q.push({u*2,v+1}); q.push({u*2+1,v+1});
            }
        }
    }
    if(c>=4&&c<=6){
        while(t--){
            cin>>n>>k;
            cin>>s;
            int b[2005];
            memset(b,0,sizeof(b));
            f[0][0].x=f[0][1].x=-1;
            for(int i=1;i<=k;i++)
            for(int j=0;j<=1;j++) f[i][j].x=100000000,f[i][j].y=-1;
            for(int i=1;;i++){
                int x=0;
                if(i<n) x=(i+1)*i/2;
                else x=(2*i-n+2)*(n-1)/2;
                if(x>k) break;
                b[x]=i;
                for(int j=0;j<=k-x;j++){
                    if(i<n){
                        if(f[j][0].x+i+1<f[j+x][0].x){
                            f[j+x][0].x=f[j][0].x+i+1;
                            f[j+x][0].y=2*j;
                        }
                    }
                    else{
                        if(f[j][0].x+i+1<f[j+x][1].x){
                            f[j+x][1].x=f[j][0].x+i+1;
                            f[j+x][1].y=2*j;
                        }
                        if(f[j][1].x+i+1<f[j+x][1].x){
                            f[j+x][1].x=f[j][1].x+i+1;
                            f[j+x][1].y=2*j+1;
                        }
                    }
                }
            }
            if(f[k][1].y==-1) cout<<"Impossible"<<endl;
            else{
                int a[2005],cnt=0;
                memset(a,0,sizeof(a));
                int u=k,v=1;
                while(u){
                    int x=f[u][v].y/2,y=f[u][v].y%2;
                    a[++cnt]=b[u-x];
                    u=x,v=y;
                }
                for(int i=1;i<cnt;i++){
                    for(int j=1;j<=a[i];j++) cout<<0;
                    cout<<1;
                }
                for(int i=1;i<=a[cnt];i++) cout<<0;
                cout<<endl;
            }
        }
    }
    if(c>=7&&c<=9){
        while(t--){
            cin>>n>>k;
            cin>>s;
            int flag[105][k+1][2];
            node dp[105][k+1][2];
            vector<int>e[105][2];
            memset(dp,0,sizeof(dp));
            memset(flag,0,sizeof(flag));
            e[0][0].push_back(0);
            e[0][1].push_back(0);
            for(int i=0;i<=100;i++){
                if(flag[0][0][0]) break;
                for(auto j:e[i][0]){
                    if(j==k&&dp[i][j][0].x!=0){
                        flag[0][0][0]=1;
                        int g=i,h=j,q=0,a[105],cnt=0;
                        memset(a,0,sizeof(a));
                        while(g){
                            int l=dp[g][h][q].x,r=dp[g][h][q].y;
                            a[++cnt]=(g-l)*2+q;
                            g=l,h=r,q=1-q;
                        }
                        for(int ii=cnt;ii>=1;ii--){
                            for(int jj=1;jj<=a[ii]/2;jj++) cout<<a[ii]%2;
                        }
                        cout<<endl;
                        break;
                    }
                    for(int p=n;;p++){
                        int x=(2*p-n+2)*(n-1)/2;
                        if(i) x+=(n-1)*i;
                        if(j+x>k||i+p>100) break;
                        if(!flag[i+p][j+x][1]){
                            e[i+p][1].push_back(j+x);
                            flag[i+p][j+x][1]=1;
                            dp[i+p][j+x][1]={i,j};
                        }
                    }
                }
                if(flag[0][0][0]) break;
                for(auto j:e[i][1]){
                    if(j==k){
                        flag[0][0][0]=1;
                        int g=i,h=j,q=1,a[1005],cnt=0;
                        memset(a,0,sizeof(a));
                        while(g){
                            int l=dp[g][h][q].x,r=dp[g][h][q].y;
                            a[++cnt]=(g-l)*2+q;
                            g=l,h=r,q=1-q;
                        }
                        for(int ii=cnt;ii>=1;ii--){
                            for(int jj=1;jj<=a[ii]/2;jj++) cout<<a[ii]%2;
                        }
                        cout<<endl;
                        break;
                    }
                    for(int p=1;;p++){
                        int x=p*(p+1)/2;
                        x+=p*i;
                        if(j+x>k) break;
                        if(!flag[i+p][j+x][0]){
                            e[i+p][0].push_back(j+x);
                            flag[i+p][j+x][0]=1;
                            dp[i+p][j+x][0]={i,j};
                        }
                    }
                }
            }
            if(!flag[0][0][0]) cout<<"Impossible"<<endl;
        }
    }
    return 0;
}
