/*
我也要参加省选吗
Win@2026SX_Day1#AK!
win没win不清楚 反正是被ak了
--luogu 635361 _EternalRegrets_
*/
#include<bits/stdc++.h>
#define int long long
using namespace std;
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);

    int _,T; cin>>_>>T;

    while(T--){
        if(_>=1 && _<=3){
            int okok; okok=0;
            int n,k; cin>>n>>k;
            string s; cin>>s;

            for(int i=(1<<(n-1));i<(1<<16);i++){
                string t; t="";
                int x; x=i;
                while(x){
                    t=(char)(x%2+'0')+t;
                    x/=2;
                }

                string ldnn; ldnn=t;

                for(int dig=ldnn.size();dig<=15;dig++){
                    t=ldnn;
                    for(int cy=1;cy<=dig-ldnn.size();cy++){
                        t="0"+t;
                    }

                    int pp; pp=0;
                    for(int j=0;j<dig-n+1;j++){
                        int f; f=0;
                        for(int k=0;k<n;k++){
                            if(t[j+k]!=s[k]){
                                break;
                            }
                            f++;
                        }

                        if(f==n){
                            pp=1;
                            break;
                        }
                    }

                    if(!pp){
                        continue;
                    }

                    int chk; chk=0;
                    for(int j=0;j<dig;j++){
                        for(int k=j;k<dig;k++){
                            string u; u="";
                            for(int l=j;l<=k;l++){
                                u+=t[l];
                            }

                            if(u<s){
                                //cout<<t<<" "<<s<<" "<<u<<" "<<j<<" "<<k<<endl;
                                chk++;
                            }
                        }
                    }

                    if(chk==k){
                        okok=1;
                        cout<<t<<endl;
                        break;
                    }

                    //cout<<t<<endl;
                }

                if(okok==1){
                    break;
                }

            }

            if(!okok){
                cout<<"Impossible\n";
            }
        }

        if(_>=4 && _<=6){
            string ans,rst,bs;
            int n,k; cin>>n>>k;
            for(int i=1;i<=n;i++){
                char c; cin>>c;
            }

            for(int i=1;i<=k;i++){
                ans+="#";
            }

            int base; base=(n)*(n-1)/2;
            for(int i=1;i<n;i++){
                rst+="0";
            }

            while(base<k){
                base+=n-1;
                rst+="0"; bs=rst;
                int tmp; tmp=base;

                while(tmp<k){
                    int delta; delta=k-tmp;
                    int l,r; l=1;r=n-1;
                    int mx; mx=-1;
                    while(l<=r){
                        int mid; mid=l+r>>1;
                        if(mid*(mid+1)/2<=delta){
                            l=mid+1;
                            mx=mid;
                        }
                        else{
                            r=mid-1;
                        }
                    }

                    bs+="1";
                    for(int i=1;i<=mx;i++){
                        bs+="0";
                    }
                    tmp+=mx*(mx+1)/2;
                }

                if(tmp==k && ans.size()>bs.size()){
                    ans=bs;
                }
            }

            if(ans[0]=='#'){
                cout<<"Impossible"<<endl;
            }
            else{
                cout<<ans<<endl;
            }
        }

        if(_>=7 && _<=9){
            int n,k; cin>>n>>k;
            if(n*(n-1)/2>k){
                cout<<"Impossible\n";
                continue;
            }


        }
    }
}
/*
The southern cross is a holy light
We are the crusaders of the southern cross...
====
Valsqotch
BREaK! BREaK! BREaK!
GIGANTOMAKIA
ViRTUS
Tsunagite
Chuten
7Wonders
*/
