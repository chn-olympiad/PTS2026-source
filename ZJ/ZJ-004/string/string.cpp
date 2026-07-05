#include<bits/stdc++.h>
using namespace std;
int n,k;
string s;
bitset<3010>f[3010][202][2],zong;
int as[100100];
int ff[100100],ch[100100][2],ct[100100][2],cs[100100][2],cp[100100];
void solve(){
    cin>>n>>k;
    cin>>s;s=" "+s;
    ff[1]=0;
    for (int i=2;i<=n;i++){
        int now=ff[i-1];
        while(now&&s[now+1]!=s[i])now=ff[now];
        if(s[now+1]==s[i])ff[i]=now+1;
        else ff[i]=0; 
        // cout<<i<<"!!!"<<ff[i]<<"\n";
    }
    for (int i=0;i<=n;i++){
        for (int t=0;t<2;t++){
            int now=i;
            if(now==n)now=ff[now];
            while(now&&s[now+1]!='0'+t)now=ff[now];
            if(s[now+1]=='0'+t)ch[i][t]=now+1;
            else ch[i][t]=0;
            cs[i][t]=ct[i][t]=0;
            for (int j=1;j<=i+1-ch[i][t];j++){
                if(j==i+1){
                    if(t==0){
                        cs[i][t]++;
                        ct[i][t]++;
                    }
                    continue;
                }
                int len=i-j+2;
                for (int k=1;k<=i-j+1;k++){
                    if(s[j+k-1]==s[k]);
                    else {len=k;break;}
                }
                cs[i][t]+=min(n-1,len-1);
                if(len==i-j+2&&((i==n&&j==1)||t==1))continue;
                if(len!=i-j+2&&s[j+len-1]>s[len])continue;
                cs[i][t]+=i-j+3-len;
                ct[i][t]++;
            }
            // cerr<<ch[i][t]<<" "<<cs[i][t]<<" "<<ct[i][t]<<" "<<i<<" "<<t<<"\n";
        }
    }

    for (int i=0;i<=n;i++){
        cp[i]=0;
        for (int j=1;j<=i;j++){
            int len=i-j+2;
            for (int k=1;k<=i-j+1;k++){
                if(s[j+k-1]==s[k]);
                else {len=k;break;}
            }
            cp[i]+=min(n-1,len-1);
            // if(len==i-j+2&&j==1&&i==n)continue;
            if(len!=i-j+2&&s[j+len-1]>s[len])continue;
            cp[i]+=i-j+2-len;
        }
        // cout<<i<<"!!!"<<cp[i]<<"\n";
    }
    // cerr<<"$$$$\n";
    int biao=min(k+1,k*2/n);
    for (int o=n;biao;o++,biao--){
        // int w=0;
        for (int i=0;i<=n;i++)
        f[0][i][0].reset(),f[0][i][1].reset();
        f[0][0][0][0]=1;
        for (int i=1;i<=o;i++){
            // w^=1;
            for (int j=0;j<=n;j++)
            f[i][j][0].reset(),f[i][j][1].reset();
            for (int j=0;j<=n;j++){
                for (int t=0;t<2;t++)
                f[i][ch[j][0]][t|(ch[j][0]==n)]|=f[i-1][j][t]<<(cs[j][0]+ct[j][0]*(o-i)),
                f[i][ch[j][1]][t|(ch[j][1]==n)]|=f[i-1][j][t]<<(cs[j][1]+ct[j][1]*(o-i));
            }
        }
        zong.reset();
        for (int j=0;j<=n;j++){
            // cout<<j<<"###"<<cp[j]<<"\n";
            zong|=(f[o][j][1]<<cp[j]);
        }
        if(zong[k]==1){
            int now=0,pp=1,w=k;
            for (int j=0;j<=n;j++)
            if(k>=cp[j]&&f[o][j][1][k-cp[j]]==1){now=j;w-=cp[j];break;}
            for (int i=o;i>=1;i--){
                int ps=0;
                for (int j=0;j<=n&&ps==0;j++){
                    for (int t=0;t<2&&ps==0;t++){
                        for (int tt=0;tt<2;tt++){
                            if(ch[j][tt]==now&&(t|(ch[j][tt]==n))==pp){
                                if(cs[j][tt]+ct[j][tt]*(o-i)<=w)
                                if(f[i-1][j][t][w-cs[j][tt]-ct[j][tt]*(o-i)]==1){
                                    w-=cs[j][tt]+ct[j][tt]*(o-i);
                                    now=j,pp=t;
                                    as[i]=tt;
                                    ps=1;break;
                                }
                            }
                        }
                    }
                }
                // cout<<pp<<"###\n";
                // cout<<
            }
            for (int i=1;i<=o;i++)
            cout<<as[i];cout<<"\n";
            return ;
        }
        bool fl=0;
        for (int i=0;i<=k;i++)
        if(zong[i]==1)fl=1;
        // if(o==54){
        // for (int i=0;i<=k;i++)
        // cerr<<zong[i];cerr<<"\n";
        // }
        if(!fl)return cout<<"Impossible\n",void();
    }return cout<<"Impossible\n",void();
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int id,T;
    cin>>id>>T;
    while(T--)solve();
}