#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll n,k;
string s;
string t,ans;
ll flag;
void dfs(ll dep,ll m){
    if(flag==1)return;
    if(dep==m+1){
        ll cnt=0,isok=0;
        for(ll i=0;i<t.size();i++){
            ll pos=-1;
            for(ll j=i;j<t.size();j++){
                if(j-i>=s.size())break;
                if(t[j]>s[j-i])break;
                if(t[j]<s[j-i]){
                    cnt+=(ll)t.size()-1-j+1;
                    break;
                }
                pos=j;
            }
            if(pos!=-1){
                cnt+=min((ll)s.size()-1,pos-i+1);
                if(pos-i+1==s.size())isok=1;
            }
            if(cnt>k)break;
        }
        if(cnt==k&&isok==1){
            flag=1;
            ans=t;
        }
        return;
    }
    t+='0';
    dfs(dep+1,m);
    t.pop_back();
    t+='1';
    dfs(dep+1,m);
    t.pop_back();
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ll c,q;
    cin>>c>>q;
    while(q--){
        cin>>n>>k;
        cin>>s;
        if(c<=3){
            ans="";
            for(ll i=1;i<=15;i++){
                flag=0;
                t="";
                dfs(1,i);
                //cout<<i<<endl;
                if(flag==1)break;
            }
            if(flag==1){
                cout<<ans<<endl;
            }else{
                cout<<"Impossible"<<endl;
            } 
            continue;
        }
        if(c>=4&&c<=6){
            t="";
            ll cnt=0,isok=0,l=(ll)s.size()-1;
            while(cnt<k){
                ll len=0;
                for(ll j=1;j<=k;j++){
                    ll tt=0;
                    if(j<=l)tt=(j+1)*j/2;
                    else tt=(j*2-l+1)*l/2;
                    if(tt+cnt<=k){
                        t+='0';
                        len=j;
                        if(len>=s.size())isok=1;
                    }else{
                        break;
                    }
                }
                ll tt=0;
                if(len<=l)tt=(len+1)*len/2;
                else tt=(len*2-l+1)*l/2;
                if(len!=0)
                    cnt+=tt;
                if(len==0)break;
                t+='1';
            }
            if(t[(ll)t.size()-1]=='1')t.pop_back();
            if(isok==1&&cnt==k){
                cout<<t<<endl;
            }else{
                cout<<"Impossible"<<endl;
            }
            continue;
        }
    }
}