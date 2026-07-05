#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
int n,k,c,T;
string s;
string t;
string ans;

int flag=0;

bool check(){
    int res=0,tmp=0;
    for(int i=0;i<t.size();i++){
        for(int j=i;j<t.size();j++){
            int g=-1;
            int siz=j-i+1;
            for(int k=i;k<=j;k++){
                if(t[k]<s[k-i]){
                    g=1;
                    break;
                }else if(t[k]>s[k-i]){
                    g=0;
                    break;
                }
            }
            if(g==-1){
                if(siz<s.size()){
                    g=1;
                }if(siz==s.size()){
                    tmp=1;
                }
            }
            if(g==1) res++;
        }
    }
    if(res==k&&tmp==1) return true;
    else return false;
}

void dfs(int step,int lim){
    if(flag==1) return ;
    if(step==lim){
        if(check()){
            ans=t;
            flag=1;
        }
        return ;
    }
    for(int i=0;i<=1;i++){
        t.push_back('0'+i);
        dfs(step+1,lim);
        t.pop_back();
    }
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>T;
    while(T--){
        cin>>n>>k;
        cin>>s;
        flag=0;
        if(c==4||c==5||c==6){
            if(n==1) cout<<"Impossible\n";
            else if(k<n*(n+1)/2-1) cout<<"Impossible\n";
            else if(k==n*(n+1)/2-1) cout<<s;
            else{
                int tmp=k-n*(n-1)/2-n+1;
                int ad=tmp/(n-1);
                ad=max(ad-n/2,0ll);
                cout<<s;
                for(int i=1;i<=ad;i++){
                    cout<<'0';
                }
                tmp=tmp-ad*(n-1);
                int reuse=0,minsiz=100000000;
                for(int j=0;j<=n/2;j++){
                    int yi=tmp-j*(n-1);
                    int siz=j;
                    if(yi<0) continue;
                    int lim=1;

                    for(;lim*(lim+1)/2<=yi;lim++);
                    for(int i=lim;i>=1;i--){
                        while(yi>=i*(i+1)/2){
                            yi-=i*(i+1)/2;
                            siz+=i+1;
                        }
                    }

                    if(siz<minsiz){
                        minsiz=siz;
                        reuse=j;
                    }
                }
                for(int i=1;i<=reuse;i++){
                    cout<<0;
                }
                tmp=tmp-reuse*(n-1);
                int lim=1;

                for(;lim*(lim+1)/2<=tmp;lim++);
                for(int i=lim;i>=1;i--){
                    while(tmp>=i*(i+1)/2){
                        tmp-=i*(i+1)/2;
                        cout<<1;
                        for(int j=1;j<=i;j++){
                            cout<<0;
                        }
                    }
                }
                cout<<"\n";
            }

        }
        if(c==1||c==2||c==3){
            for(int i=1;i<=15;i++){
                dfs(0,i);
                if(flag==1) break;
            }
            if(flag==1) cout<<ans<<'\n';
            else cout<<"Impossible\n";
        }
        if(c==7||c==8||c==9){
            if(k<n*(n+1)/2-1) cout<<"Impossible\n";
            else if(k==n*(n+1)/2-1) cout<<s;
            else{
                int lim=1;
                for(;lim*(lim+1)/2<=k;lim++);
                int tmp=(lim+1)*lim/2-1-k;
                int lin=lim-n;
                if(lin<tmp){
                    if(lin*(lin+1)-1<tmp){
                        cout<<"Impossible\n";
                    }
                    else{
                        int yi=tmp;
                        int ggg=0;
                        for(int i=1;i<=lin;i++){
                            yi-=i+1;
                            if(yi%(i+1)==0&&yi/(i+1)<=lin-i){
                                for(int j=1;j<=lin-(yi/(i+1))-i;j++){
                                    cout<<0;
                                }
                                cout<<s;
                                for(int j=1;j<=i;j++){
                                    cout<<1;
                                }
                                for(int j=1;j<=yi/(i+1);j++){
                                    cout<<0;
                                }
                                ggg=1;
                                break;
                            }
                        }
                        if(ggg==0) cout<<"Impossible\n";
                    }
                }else{
                    for(int i=tmp+1;i<=lin;i++){
                        cout<<'0';
                    }
                    cout<<s;
                    for(int i=1;i<=tmp;i++){
                        cout<<0;
                    }
                }
                cout<<'\n';
            }
        }
        else{
            cout<<s;
        }
    }
    return 0;
}
