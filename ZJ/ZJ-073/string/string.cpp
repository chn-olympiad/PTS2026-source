#include<bits/stdc++.h>
#define For(i,il,ir) for(int i=(il);i<=(ir);i++)
#define Rof(i,ir,il) for(int i=(ir);i>=(il);i--)
using namespace std;

int n,K;
string s;

//solve1
string t;
int cmp(int st,int ed){
    for(int i=0,j=st;i<n && j<=ed;i++,j++){
        if(s[i]!=t[j]){
            return s[i]<t[j]?-1:1;
        }
    }
    int len2=ed-st+1;
    if(n!=len2) return n<len2?-1:1;
    return 0;
}
bool check(int v,int len){
    bool flag=false;
    int cnt=0; t="";
    For(i,0,len-1){
        if(v>>i&1) t=t+'1';
        else t=t+'0';
    }
    // cout<<t<<endl;
    For(i,0,len-1){
        For(j,i,len-1){
            int c=cmp(i,j);
            // cout<<i<<' '<<j<<' '<<c<<endl;
            if(c==0) flag=true;
            else if(c==1) cnt++;
        }
    }
    return cnt==K && flag;
}
void solve1()
{
    cin>>n>>K;
    cin>>s;

    // assert(check(10,4));

    For(len,n,15){
        For(S,0,(1<<len)-1){
            if(check(S,len)){
                cout<<t<<"\n";
                return;
            }
        }
    }
    cout<<"Impossible\n";
}

int anslen;
string ans;
void check2(int k){
    // cout<<k<<endl;
    t=s;
    Rof(i,n-1,1){
        if(k==0) break;
        while(i*(i+1)/2<=k){
            t+='1';
            For(j,1,i) t+='0';
            k-=i*(i+1)/2;
        }
    }
    if(!anslen || t.size()<anslen) ans=t,anslen=t.size();
}
void solve2()
{
    cin>>n>>K;
    cin>>s;
    
    int len=n,sum=n*(n+1)/2-1;

    if(sum>K){
        cout<<"Impossible\n";
        return;
    }
    ans="",anslen=0;
    check2(K-sum);
    while(sum+(n-1)<=K){
        s+='0';
        sum+=(n-1);
        len++;
        check2(K-sum);
        // cout<<ans<<"\n";
    }
    cout<<ans<<"\n";
}

signed main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    int c,T;cin>>c>>T;

    // int res=0;
    // For(i,1,15){
        // int tmp=(1<<i)*i*i*i;
        // res+=tmp;
    // }
    // cout<<res<<endl;

    if(c<=3){
        while(T--) solve1();
    }else if(c<=6){
        while(T--) solve2();
    }
    return 0;
}