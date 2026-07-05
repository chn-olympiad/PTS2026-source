#include<bits/stdc++.h>
using namespace std;
#define int long long
int read(){
    char ch=getchar();
    int n=0,f=1;
    while(!isdigit(ch)){
        if(ch=='-')f=-1;
        ch=getchar();
    }
    while(isdigit(ch)){
        n=n*10+ch-'0';
        ch=getchar();
    }
    return n*f;
}
int c,t;
int n,k;
char s[205];
int val[3005];
int dp[3005][2];
pair<int,int>fr[3005][2];
int dp2[105][2005][2];
array<int,3> fr2[105][2005][2];
void no(){cout<<"Impossible\n";}
int getz(int l,int r,int len){
    return (len-l+1+len-r+1)*(r-l+1)/2;
}
int geto(int l,int r,int len){
    if(len==1)return 0;
    //r-n+2~r
    int val=(len-r+1+len-(r-n+2)+1)*(r-(r-n+2)+1)/2;
    val+=(n-1)*(r-n+1-l+1);
    return val;
    //l~r-n+1
}
void solve(){
    n=read(),k=read();
    scanf("%s",s+1);
    if(c<=3){
        string S="";
        for(int i=1;i<=n;i++)S+=s[i];
        for(int i=n;i<=15;i++){
            for(int j=0;j<(1<<i);j++){
                string tmp="";
                for(int k=0;k<i;k++){
                    if(j&(1<<k))tmp+='1';
                    else tmp+='0';
                }
                bool ok=0;
                for(int k=0;k+n-1<i;k++){
                    if(tmp.substr(k,n)==S)ok=1;
                }
                if(!ok)continue;
                int cnt=0;
                for(int k=0;k<i;k++){
                    for(int x=1;k+x-1<i;x++){
                        if(tmp.substr(k,x)<S){
                            cnt++;
                        }
                    }
                }
                if(cnt==k){
                    cout<<tmp<<"\n";
                    return;
                }
            }
        }
        no();
        return;
    }
    if(c<=6){
        if(n==1){
            no();
            return;
        }
        val[0]=0;
        for(int i=1;i<=k;i++){
            //one segment of i zeros.
            val[i]=val[i-1]+min(i,n-1);
        }
        for(int j=0;j<=k;j++)for(int x=0;x<2;x++)dp[j][x]=(1ll<<60),fr[j][x]={-1,-1};
        dp[0][0]=0;
        for(int i=1;i<=k;i++)if(val[i]<=k)dp[val[i]][(i>=n)]=i,fr[val[i]][(i>=n)]={i,0};
        for(int i=1;i<=k;i++){
            for(int j=0;j<2;j++){
                for(int x=1;x<=k;x++){
                    if(i+val[x]<=k){
                        if(dp[i][j]+x+1<dp[i+val[x]][j|(x>=n)]){
                            dp[i+val[x]][j|(x>=n)]=dp[i][j]+x+1;
                            fr[i+val[x]][j|(x>=n)]={x,j};
                        }
                        //dp[i+val[x]][j|(x>=n)]=min(dp[i+val[x]][j|(x>=n)],dp[i][j]+x+1);
                    }
                }
            }
        }
        if(dp[k][1]>=(1<<30)){
            no();return;
        }
        pair<int,int> now={k,1};
        vector<int> seq;
        while(now!=(pair<int,int>){0,0}){
            seq.push_back(fr[now.first][now.second].first);
            int v=seq.back();
            pair<int,int> tp=fr[now.first][now.second];
            now.first-=val[v];
            now.second=tp.second;
        }
        reverse(seq.begin(),seq.end());
        for(int i=1;i<=seq[0];i++)cout<<0;
        for(int i=1;i<(int)seq.size();i++){
            cout<<1;
            for(int j=1;j<=seq[i];j++)cout<<0;
        }
        cout<<"\n";return;
        //dp[i][j][k]: i segments. sum val is j. have there occured a length >=n? minimum sum of i-1+segments length sum.
    }
    if(c<=9){
        //cout<<getz(1,5,56)<<' '<<geto(6,53,56)<<' '<<getz(54,56,56)<<"\n";
        for(int len=n;len<=100;len++){
            if(len*(len+1)/2<=k)continue;
            for(int j=0;j<=len;j++)for(int x=0;x<=k;x++)for(int y=0;y<2;y++){
                dp2[j][x][y]=1ll<<60,fr2[j][x][y]={-1,-1,-1};
            }
            //[l,r] zero. len-r+1~len-l+1
            //(2len-r-l+2)*(r-l+1)/2.
            //[l,r] one.
            //(n-1)*(r-n-l+3) ()
            for(int j=1;j<=len;j++){
                ///[1,j]
                int val=getz(1,j,len);
                if(val<=k){
                    dp2[j][val][0]=1;
                    fr2[j][val][0]={0,0,0};
                }
                if(j>=n){
                    val=geto(1,j,len);
                    if(val<=k){
                        dp2[j][val][1]=1;
                        fr2[j][val][1]={0,0,0};
                    }
                }
            }
            for(int j=1;j<=len;j++){
                for(int x=0;x<=k;x++){
                    for(int y=0;y<2;y++){
                        if(dp2[j][x][y]==(1ll<<60))continue;
                        if(!y&&j+n>len)continue;
                        if(!y){
                            for(int z=j+n;z<=len;z++){
                                //[j+1,z]
                                if(x+geto(j+1,z,len)<=k){
                                    dp2[z][x+geto(j+1,z,len)][1]=1;
                                    fr2[z][x+geto(j+1,z,len)][1]={j,x,y};
                                }
                            }
                        }
                        else{
                            for(int z=j+1;z<=len;z++){
                                if(x+getz(j+1,z,len)<=k){
                                    dp2[z][x+getz(j+1,z,len)][0]=1;
                                    fr2[z][x+getz(j+1,z,len)][0]={j,x,y};
                                }
                            }
                        }
                    }
                }
            }
            for(int j=0;j<2;j++){
                if(dp2[len][k][j]!=(1ll<<60)){
                    array<int,3> cur={len,k,j};
                    vector<pair<int,int>> seq;
                    while(cur!=(array<int,3>){0,0,0}){
                        array<int,3> ne=fr2[cur[0]][cur[1]][cur[2]];
                        seq.push_back({cur[0]-ne[0],cur[2]});
                        cur=ne;
                    }
                    reverse(seq.begin(),seq.end());
                    for(auto v:seq){
                        for(int it=1;it<=v.first;it++){
                            cout<<v.second;
                        }
                    }
                    cout<<"\n";
                    return;
                }
            }
        }
        no();return;
    }
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    c=read(),t=read();
    while(t--)solve();
    return 0;
}
/*
g++ -std=c++14 -O2 -fsanitize=address,undefined -Wall -Wextra string.cpp -o string
time ./string
*/