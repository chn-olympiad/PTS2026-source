#include <bits/stdc++.h>
using namespace std;
int n,k;
string str,ans;
namespace all0{
    int dp[2005],pre[2005],len[2005];
    void mk(int n,int k,string str){

        memset(dp,0x3f,sizeof(dp));
        memset(pre,0,sizeof(pre));
        memset(len,0,sizeof(len));
        for(int i=n;i<=2000;i++){
            int tot=0;
            for(int j=1;j<n;j++)
                tot+=i-j+1;
            if(tot<=2000){
                if(dp[tot]>i){
                    dp[tot]=i;
                    pre[tot]=0;
                    len[tot]=i;
                }
            }
        }
        for(int i=1;i<=2000;i++){
            int tot=0;
            for(int j=1;j<n;j++){
                tot+=max(0,i-j+1);
            }
            if(tot<=2000){
                for(int j=0;j<=2000-tot;j++){
                    if(dp[j]+1+i<dp[j+tot]){
                        dp[j+tot]=dp[j]+1+i;
                        pre[j+tot]=j;
                        len[j+tot]=i;
                    }
                }
            }
        }
        int val=k;
        if(dp[val]>1e9){
            cout<<"Impossible\n";
            return ;
        }
        string s;
        while(val){
            for(int j=0;j<len[val];j++)s+='0';
            s+='1';
            val=pre[val];
        }
        s.pop_back();
        cout<<s<<'\n';
    }
    void solve(){
        int n,k;
        string str;
        cin>>n>>k>>str;
        mk(n,k,str);
    }
}
namespace all1{
    int dp[2005][2005][2],pre[2005][2005][2],Len[2005][2005][2],pok[2005][2005][2],pcnt[2005][2005][2];
    int val[2005];
    void solve(){
        int n,k;
        string str;
        cin>>n>>k>>str;
        memset(dp,0x3f,sizeof(dp));
        dp[0][0][0]=0;
        memset(val,0,sizeof(val));
        for(int len=0;len<=2000;len++){
            for(int j=1;j<n;j++){
                val[len]+=max(0,len-j+1);
            }
        }//return ;
        // cout<<val[48];
        for(int k=0;k<=2000;k++){
            for(int len=0;len<=2000;len++){
                for(int cnt0=0;cnt0*len<=2000&&cnt0<=200;cnt0++){
                    int tot=val[len];
                    tot+=cnt0*len+cnt0+1;
                    if(k+tot<=2000&&cnt0+1<=2000)for(int ok:{0,1}){
                        if(dp[k+tot][cnt0+1+min(len,n-1)][ok||(len>=n)]>dp[k][cnt0][ok]+len+1)
                            dp[k+tot][cnt0+1+min(len,n-1)][ok||(len>=n)]=dp[k][cnt0][ok]+len+1,
                            Len[k+tot][cnt0+1+min(len,n-1)][ok||(len>=n)]=len,
                            pre[k+tot][cnt0+1+min(len,n-1)][ok||(len>=n)]=k,
                            pok[k+tot][cnt0+1+min(len,n-1)][ok||(len>=n)]=ok,
                            pcnt[k+tot][cnt0+1+min(len,n-1)][ok||(len>=n)]=cnt0;
                    }
                }
            }
        }
        string ans;
        int K=0,C=0,OK=0,DP=1e9;
        for(int L=0;L<=2000;L++){
            int tot=0;
            for(int j=1;j<n;j++){
                tot+=max(0,L-j+1);
            }
            for(int cnt=0;cnt*L<=2000&&cnt<=200;cnt++)for(int ok:{0,1}){
                if(ok==0&&L<n)continue;
                int tt=tot+cnt*L;
                if(tt<=k&&dp[k-tt][cnt][ok]+L<DP){
                    K=k-tt;
                    C=cnt;
                    OK=ok;
                    DP=dp[k-tt][cnt][ok]+L;
                }
            }
        }
        if(DP>=1e9){
            cout<<"Impossible\n";
            return ;
        }
        // cout<<DP<<'\n';
        for(int L=0;L<=2000;L++){
            int tot=0;
            for(int j=1;j<n;j++){
                tot+=max(0,L-j+1);
            }
            for(int cnt=0;cnt*L<=2000&&cnt<=200;cnt++)for(int ok:{0,1}){
                if(ok==0&&L<n)continue;
                int tt=tot+cnt*L;
                if(tt<=k&&dp[k-tt][cnt][ok]+L==DP&&K==k-tt&&C==cnt&&OK==ok){
                    for(int i=1;i<=L;i++){
                        ans+='1';
                    }//return ;
                    while(K){
                        int L=Len[K][C][OK];
                        int pr=pok[K][C][OK],t=pcnt[K][C][OK];
                        K=pre[K][C][OK];
                        OK=pr;
                        C=t;
                        ans+='0';
                        for(int i=1;i<=L;i++){
                            ans+='1';
                        }
                    }
                    reverse(ans.begin(),ans.end());
                    cout<<ans<<'\n';
                    return;
                }
            }
        }
        return ;
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,T;
    cin>>c>>T;
    if(4<=c&&c<=6){
        while(T--)all0::solve();
        return 0;
    }
    if(7<=c&&c<=9){
        while(T--)all1::solve();
        return 0;
    }
    while(T--){
        cin>>n>>k;
        cin>>str;
        queue<pair<string,vector<string> > >q;
        q.push({"",{}});
        ans="Impossible";
        while(q.size()){
            string s=q.front().first;
            vector<string>ve=q.front().second;
            q.pop();
            if(s.size()==n&&s!=str){
                continue;
            }
            int tot=0,ok=0;
            for(auto c:ve){
                if(c==str){
                    if(tot==k){
                        ok=1;
                    }
                    break;
                }
                tot++;
            }
            if(ok){
                ans=s;
                break;
            }
            if(s.size()==15)continue;
            vector<string>ve1=ve,ve2=ve;
            for(int i=0;i<=s.size();i++){
                string t;
                for(int j=i;j<s.size();j++){
                    t+=s[j];
                }
                t+='0';
                ve1.insert(lower_bound(ve1.begin(),ve1.end(),t),t);
                t.pop_back();
                t+='1';
                ve2.insert(lower_bound(ve2.begin(),ve2.end(),t),t);
            }
            q.push({s+'0',ve1});
            q.push({s+'1',ve2});
        }
        cout<<ans<<'\n';
    }
}