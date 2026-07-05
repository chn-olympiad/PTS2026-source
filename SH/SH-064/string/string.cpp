#include<bits/stdc++.h>
#define pb push_back
using namespace std;
constexpr int N=1000009,inf=1e9;
void solvebf(){
    int n,K;
    cin>>n>>K;
    string s;
    cin>>s;
    for(int len=s.size();len<=15;len++){
        int o=len-s.size();
        for(int j=0;j<(1<<o);j++){
            string t="";
            for(int k=0;k<o;k++) t.pb('0'+(j>>k&1));
            for(int k=0;k<=o;k++){
                string now="";
                for(int l=0;l<k;l++) now.pb(t[l]);
                now+=s;
                for(int l=k;l<o;l++) now.pb(t[l]);
                int ret=0;
                for(int l=0;l<len;l++){
                    for(int r=l;r<len;r++){
                        string tmp=now.substr(l,r-l+1);
                        if(tmp<s) ret++;
                    }
                }
                // cout<<now<<" "<<ret<<"\n";
                if(ret==K){
                    cout<<now<<"\n";
                    return;
                }
            }
        }
    }
    cout<<"Impossible\n";
}
void solve0(){
    // cerr<<"???\n";
    int n,K;
    cin>>n>>K;
    string s; cin>>s;
    int dis=n*(n+1)/2-1;
    if(K<dis){
        cout<<"Impossible\n";
        return;
    }
    else if(K==dis){
        cout<<s<<"\n";
        return;
    }
    vector<int> dp(K+1,inf),frm(K+1,-1);
    dp[0]=0;
    for(int i=1;i<n;i++){
        int x=i*(i+1)/2;
        for(int k=x;k<=K;k++){
            if(dp[k-x]+i<dp[k]){
                dp[k]=dp[k-x]+i+1;
                frm[k]=i;
            }
            // dp[k]=min(dp[k+x],dp[k]+i);
        }
    }
    K-=dis; int one=0;
    pair<int,int> bst={0,0};
    int ans=1e9;
    for(int j=K;j>=0;j-=(n-1),one++){
        if(one+dp[j]<ans){
            ans=one+dp[j];
            bst={one,j};
        }
    }
    // cout<<bst.first<<" "<<bst.second<<"\n";
    cout<<s;
    for(int j=1;j<=bst.first;j++) cout<<"0";
    int k=bst.second;
    while(k!=0){
        cout<<"1";
        for(int j=1;j<=frm[k];j++) cout<<"0";
        k-=frm[k]*(frm[k]+1)/2;
    }
    cout<<"\n";
}
void solvegg(){
    int n,K;
    cin>>n>>K;
    string s;
    cin>>s;
    int ret=0;
    for(int l=0;l<n;l++){
        for(int r=l;r<n;r++){
            string tmp=s.substr(l,r-l+1);
            if(tmp<s) ret++;
        }
    }
    // cout<<now<<" "<<ret<<"\n";
    if(ret==K){
        cout<<s<<"\n";
        return;
    }
    else if(ret>K){
        cout<<"Impossible\n";
        return;
    }
    for(int len=0;len<=15;len++){
        int o=len;
        for(int j=0;j<(1<<o);j++){
            string t="";
            for(int k=0;k<o;k++) t.pb('0'+(j>>k&1));
            for(int k=0;k<=o;k++){
                string now="";
                for(int l=0;l<k;l++) now.pb(t[l]);
                now+=s;
                for(int l=k;l<o;l++) now.pb(t[l]);
                int ret=0;
                string tmp;
                for(int l=0;l<n+len;l++){
                    tmp="";
                    for(int r=l;r<n+len;r++){
                        tmp.pb(now[r]);
                        if(r-l<s.size()&&tmp[r-l]<s[r-l]){
                            ret+=(n+len-r);
                            break;
                        }
                        else if(tmp<s) ret++;
                        else break;
                        // if(tmp.size())
                    }
                    if(ret>K) break;
                }
                if(ret==K){
                    cout<<now<<"\n";
                    return;
                }
            }
        }
    }
    cout<<"Impossible\n";
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,t;
    cin>>c>>t;
    if(c<=3) while(t--) solvebf();
    else if(c<=6) while(t--) solve0();
    else while(t--) solvegg();
    // else if(c<=9) while(t--) solve1();
}