#include<bits/stdc++.h>
using namespace std;
int kmp[303];
int dep[303];
bitset<2003>dp[1003][1503][2];
int dd[1003][1503][2];
int nxt[20004][2];
int cnt=0;
int fc[20004];
int fail[20004];
int newnode(){
    nxt[cnt][0]=nxt[cnt][1]=0;
    fc[cnt]=0;fail[cnt]=0;
    return cnt++;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,t;
    cin>>c>>t;
    while(t--){
        int n;
        cin>>n;
        int k;
        cin>>k;
        string s;
        cin>>s;
        if(s=="00"){
            if(k==1)cout<<"Impossible\n";
            else{
                for(int i=1;i<=k;i++)cout<<"0";
                cout<<'\n';
            }
            continue;
        }
        cnt=1;
        newnode();
        s='#'+s;
        for(int i=1;i<=n;i++){
            int nc=1;
            for(int j=i;j>=1;j--){
                bool fl=s[j]-'0';
                // if(i==j)fl^=1;
                if(!nxt[nc][fl]){
                    nxt[nc][fl]=newnode();
                }
                nc=nxt[nc][fl];
            }
            assert(!fc[nc]);
            fc[nc]=i;
        }
        fail[1]=1;
        queue<int>p;
        if(!nxt[1][0]){
            nxt[1][0]=1;
        }else{
            fail[nxt[1][0]]=1;
            p.push(nxt[1][0]);
        }
        if(!nxt[1][1]){
            nxt[1][1]=1;
        }else{
            fail[nxt[1][1]]=1;
            p.push(nxt[1][1]);
        }
        
        while(p.size()){
            auto x=p.front();p.pop();
            //nxt[x][to]=nxt[]
            for(int id=0;id<=1;id++){
                if(!nxt[x][id])nxt[x][id]=nxt[fail[x]][id];
                else{
                    fail[nxt[x][id]]=nxt[fail[x]][id];
                    p.push(nxt[x][id]);
                }
            }
            fc[x]=max(fc[x],fc[fail[x]]);
        }
        
        dp[0][1][0][0]=1;
        bool ff=0;
        for(int f=1;f<=1000;f++){
            for(int d=1;d<=cnt-1;d++){
                for(int id=0;id<=1;id++){
                    dp[f][d][id].reset();
                }
            }
            for(int d=1;d<=cnt-1;d++){
                for(int tc=0;tc<=1;tc++){
                    dd[f-1][d][tc]=fc[nxt[d][tc]];
                    if(fc[nxt[d][tc]]==n)dd[f-1][d][tc]--;
                    if(fc[nxt[d][tc]]!=f&&fc[nxt[d][tc]]!=n){
                        if(s[fc[nxt[d][tc]]+1]=='1')dd[f-1][d][tc]=f;
                    }
                } 
                for(int id=0;id<=1;id++){
                    for(int tc=0;tc<=1;tc++){
                        int tid=id|fc[nxt[d][tc]]==n;
                        dp[f][nxt[d][tc]][tid]|=dp[f-1][d][id]<<dd[f-1][d][tc];
                    }
                }
            }
            for(int i=1;i<=cnt-1;i++){
                if(dp[f][i][1][k]){
                    int a=i,b=1,c=k;
                    string ans="";
                    // cerr<<dd[2][4][][0]<<'\n';
                    for(int pos=f-1;pos>=0;pos--){
                    #define f sdefgwe
                        for(int d=1;d<=cnt-1;d++){
                            for(int id=0;id<=b;id++){
                                for(int tc=0;tc<=1;tc++){
                                    int tid=id|fc[nxt[d][tc]]==n;
                                    int shift=dd[pos][d][tc];
                                    if(nxt[d][tc]==a&&tid==b&&c>=shift&&dp[pos][d][id][c-shift]){
                                        ans+=char('0'+tc);
                                        a=d;b=id;c-=shift;
                                        goto z;
                                    }
                                }
                            }
                        }
                        assert(0);
                        z:;

                    }
                    cout<<ans<<'\n';
                    ff=1;
                    break;
                }
            }
            if(ff)break;
            

        }
        if(!ff)cout<<"Impossible\n";

    }

}