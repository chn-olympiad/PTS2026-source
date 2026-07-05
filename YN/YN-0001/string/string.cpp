#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
typedef long long ll;
using namespace std;
const int N=3000;
int C,T,n,k;
string s,ans;
bool check1() {
    int len1=s.length(),len2=ans.length();
    //cout<<s<<" "<<ans<<endl;
    for(int i=0;i+len1-1<len2;i++) {
        bool res=1;
        for(int j=0;j<len1;j++) if(ans[i+j]!=s[j]) res=0;
        if(res) return 1;
    }
    return 0;
}
int check2() {
    int res=0;
    int len1=s.length(),len2=ans.length();
    for(int i=0;i<len2;i++) {
        bool qaq=1,same=1;
        for(int j=i;j<len2;j++) {
            if(ans[j]<s[j-i]&&j-i<len1) qaq=0;
            if(ans[j]!=s[j-i]&&j-i<len1) same=0;
            if(ans[j]>s[j-i]&&qaq&&j-i<len1) break;
            if(j-i+1==len1&&same) break;
            res++;
        }
    }
    return res;
}
void solveA() {
    for(int len=n;len<=15;len++) {
        for(int i=0;i<(1<<len);i++) {
            ans.clear();
            for(int j=0;j<len;j++) ans.push_back('0'+((i>>j)&1));
            if(!check1()) continue;
                //cout<<ans<<" : ";
            if(check2()==k) {
                cout<<ans<<"\n";
                return;
            }
        }
    }
    puts("Impossible");
    return;
}
int val[N],minn[N],sit[N];
void solveB() {
    int mincost=INF,usesit=-1,uselen=-1;
    for(int i=n;i<=k;i++) {
        int value=(i-n+1)*(n-1)+n*(n-1)/2;
        if(value>k) break;
        if(k-value>55) continue;
        if(sit[k-value]/(1LL<<(n-1))) continue;
        if(i+minn[k-value]<mincost) {
            mincost=i+minn[k-value];
            usesit=sit[k-value],uselen=i;
        }
    }

    if(uselen!=-1) {
        ans.clear();
        for(int i=1;i<=uselen;i++) ans.push_back('0');
        for(int i=1;i<=10;i++) {
            if(!((usesit>>(i-1))&1)) continue;
            ans.push_back('1');
            for(int j=1;j<=i;j++) ans.push_back('0');
        }
        cout<<ans;
        printf("\n");
        return;
    }
    puts("Impossible");
    return;
}
int main() {
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&C,&T);
    if(4<=C&&C<=6) {
        for(int i=1;i<=99;i++) minn[i]=INF;
        for(int i=1;i<=10;i++) val[i]=val[i-1]+i;
        for(int i=1;i<(1<<10);i++) {
            int res=0,cost=0;
            for(int j=1;j<=10;j++) {
                if(!((i>>(j-1))&1)) continue;
                res+=val[j];
                cost+=j+1;
            }
            if(cost<minn[res]) minn[res]=cost,sit[res]=i;
        }
    }
    while(T--) {
        scanf("%d%d",&n,&k);
        cin>>s;
        if(C<=3) solveA();
        else if(4<=C&&C<=6) solveB();
    }
    return 0;
}
