#include<bits/stdc++.h>
using namespace std;
const int N=2005;
string ss;
int n,k,id,T,a[N],b[N],bin,tp[N],dp[N];
vector<int> ans;
bool check(){
    int now=1;
    for(int i=1;i<=bin;i++){
        // cerr<<now<<" "<<n<<" "<<now+i-1<<" "<<bin<<'\n';
        while(now<=n&&now+i-1<=bin&&b[i+now-1]==a[now]){
            now++;
            // cerr<<now<<'\n';
        }
        if(now==n+1) return true;
        else now=1;
    }
    return false;
}
int calc(){
    int now=1,cnt=0;
    for(int i=1;i<=bin;i++){
        now=1;
        while(b[i+now-1]==a[now]&&now+i-1<=bin&&now<=n) cnt++,now++;
        if(now==n+1) cnt--;
        else if(a[now]>b[i+now-1]) cnt+=(bin-i-now+2);
        // cout<<cnt<<" "<<i<<'\n';
    }
    // cout<<' '<<cnt<<'\n';
    return cnt;
}
int solve1(){
    for(bin=n;bin<=15;bin++){
        for(int i=0;i<(1<<bin);i++){
            for(int j=0;j<bin;j++){
                b[bin-j]=((i>>j)&1);
            }
            // cout<<i<<'\n';
            if(!check()) continue;
            if(calc()!=k) continue;
            else return bin;
        }
    }
    return -1;
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>id>>T;
    while(T--){
        cin>>n>>k;
        cin>>ss;
        for(int i=0;i<ss.size();i++) a[i+1]=ss[i]-'0';
        if(id<=-1){
            int tmp=solve1();
            if(tmp==-1) cout<<"Impossible";
            for(int i=1;i<=tmp;i++) cout<<b[i];
            cout<<'\n';
        }
        else if(id<=6){
            int tot=n*(n-1)/2-1;
            if(tot>k){
                cout<<"Impossible"<<'\n';
                continue;
            }
            for(int i=2000;i>=2;i--){
                int l=i-n;
                int ll;
                if(l<0) ll=i*(i+1)/2;
                else ll=(n+1)*n/2+l*(n-1)-1;
                tp[i]=ll;
            }
            dp[0]=1;
            for(int i=0;i<=2000;i++){
                for(int j=2;j<=2000;j++){
                    if(tp[j]+i>2000) break;
                    dp[tp[j]+i]|=dp[i];
                }
            }
            while(k){
                for(int i=2000;i>=2;i--){
                    if(tp[i]>k) continue;
                    while(dp[k-tp[i]]){
                        ans.push_back(i);
                        k-=tp[i];
                    }
                }
            }
            for(int i=0;i<ans.size();i++){
                for(int j=ans[i];j>=1;j--) cout<<0;
                if(i!=ans.size()-1) cout<<1;
            }
            ans.clear();
            for(int i=1;i<=2000;i++) dp[i]=0,tp[i]=0;
            cout<<'\n';
        }
    }

    return 0;
}