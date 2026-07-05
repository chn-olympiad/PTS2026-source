#include<bits/stdc++.h>
using namespace std;
const int N=205;
bitset<2005>f[4015][55][2][4];//in status full
int cnt[4015][55][2][4];
int wst,T;
int n,K;
char a[205];
int s0=0,s1=0;
int chk(int in,int cnt0,int cnt1){
    int re=0;
    re+=((cnt0>=s0&&cnt1>=s1)|(in&1));
    re+=2*(cnt1>=s1);
    return re;
}
void clr(int x){
    for(int i=1;i<=x;i++)for(int j=0;j<=n;j++)for(int fl:{0,1})for(int in:{0,1,2,3}){
        f[i][j][fl][in]=0;
        cnt[i][j][fl][in]=0;
    }
}
void write(int i,int nj,int nfl,int nin,int nK){
    //cout<<"!!"<<i<<" "<<nj<<" "<<nfl<<" "<<nin<<" "<<nK<<'\n';
    if(i==1)return;
    i--;
    nK-=cnt[i][nj][nfl][nin];
    for(int j=0;j<=n;j++)for(int fl:{0,1})for(int in:{0,1,2,3}){
        if(fl==1){
            int now0=min(j+1,n),now1=(in&2)?n:0;
            if(min(j+1,n)==nj&&fl==nfl&&chk(in,now0,now1)==nin&&f[i][j][fl][in][nK]){
                cout<<0;
                write(i,j,fl,in,nK);
                return;
            }
            now0=0,now1=1;
            if(1==nj&&0==nfl&&chk(in,now0,now1)==nin&&f[i][j][fl][in][nK]){
                cout<<1;
                write(i,j,fl,in,nK);
                return;
            }
            f[i+1][1][0][chk(in,now0,now1)]|=f[i][j][fl][in];
        }
        else{
            int now0=0,now1=min(j+1,n);
            if(min(j+1,n)==nj&&fl==nfl&&chk(in,now0,now1)==nin&&f[i][j][fl][in][nK]){
                cout<<1;
                write(i,j,fl,in,nK);
                return;
            }
            now0=1,now1=j;
            if(1==nj&&1==nfl&&chk(in,now0,now1)==nin&&f[i][j][fl][in][nK]){
                cout<<0;
                write(i,j,fl,in,nK);
                return;
            }
            f[i+1][1][1][chk(in,now0,now1)]|=f[i][j][fl][in];
        }
    }
}
void solvesp(){
    s0=s1=0;
    for(int i=1;i<=n;i++){
        if(a[i]=='0')s0++;
        if(a[i]=='1')s1++;
    }
    int full=0;
    int now0=0,now1=0;
    //cout<<"~~~~~"<<s0<<" "<<s1<<'\n';
    f[1][0][0][chk(0,now0,now1)][0]=1;
    //cout<<"---"<<chk(0,now0,now1)<<'\n';
    for(int i=1;i<=2*K+10;i++){
        for(int j=0;j<=n;j++)for(int fl:{0,1})for(int in:{0,1,2,3}){
            if(fl==1){
                int now0=min(j+1,n),now1=(in&2)?n:0;
                f[i+1][min(j+1,n)][fl][chk(in,now0,now1)]|=f[i][j][fl][in];
                now0=0,now1=1;
                f[i+1][1][0][chk(in,now0,now1)]|=f[i][j][fl][in];
            }
            else{
                int now0=0,now1=min(j+1,n);
                f[i+1][min(j+1,n)][fl][chk(in,now0,now1)]|=f[i][j][fl][in];
                now0=1,now1=j;
                f[i+1][1][1][chk(in,now0,now1)]|=f[i][j][fl][in];
            }
        }
        for(int j=0;j<=n;j++)for(int fl:{0,1})for(int in:{0,1,2,3}){
            int now0=0,now1=0;
            if(fl==1)now0=j,now1=(in&2)?s1:0;
            else now0=0,now1=j;
            if(now0>s0)cnt[i][j][fl][in]=i;
            else if(now0<s0)cnt[i][j][fl][in]=now0;
            else{
                if(now1<s1)cnt[i][j][fl][in]=i;
                else cnt[i][j][fl][in]=n-1;
            }
            cnt[i][j][fl][in]=min(cnt[i][j][fl][in],i);
            f[i+1][j][fl][in]<<=cnt[i][j][fl][in];
            //cout<<":::"<<i<<" "<<j<<" "<<fl<<" "<<in<<" "<<cnt[i][j][fl][in]<<'\n';
        }
        for(int j=0;j<=n;j++)for(int fl:{0,1})for(int in:{1,3}){
            if(f[i+1][j][fl][in][K]==1){
                write(i+1,j,fl,in,K);
                cout<<'\n';
                clr(i+1);
                return;
            }
        }
    }
    cout<<"Impossible"<<'\n';
    clr(2*K+10+1);
}
char b[N];
int chk(int l1,int r1,int l2,int r2){
    while(l1<=r1&&l2<=r2){
        if(b[l2]!=a[l1])return a[l1]>b[l2];
        l1++,l2++;
    }
    return (r1-l1+1)>(r2-l2+1);
}
bool same(int l1,int r1,int l2,int r2){
    while(l1<=r1&&l2<=r2){
        if(b[l2]!=a[l1])return false;
        l1++,l2++;
    }
    return (r1-l1+1)==(r2-l2+1);
}
void solveforce(){
    for(int len=n;len<=15;len++){
        for(int j=0;j<(1<<len);j++){
            for(int k=1;k<=len;k++){
                if((j>>(k-1))&1)b[k]='1';
                else b[k]='0';
            }
            int ans=0,fl=0;
            for(int k=1;k<=len;k++)for(int l=k;l<=len;l++){
                if(same(1,n,k,l))fl=1;
                if(chk(1,n,k,l))ans++;
            }
            if(ans==K&&fl){
                for(int k=1;k<=len;k++)cout<<b[k];
                cout<<'\n';
                return;
            }
        }
    }
    cout<<"Impossible"<<'\n';
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    //cerr<<sizeof(f)/1024/1024<<'\n';
    cin>>wst>>T;
    while(T--){
        cin>>n>>K;
        for(int i=1;i<=n;i++)cin>>a[i];
        if(4<=wst&&wst<=12)solvesp();
        else{
            solveforce();
        }
    }
    return 0;
}
