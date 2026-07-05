#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int mod=998244353;

namespace Rewrite{
    int n,m,a[255],b[255],c[550];
    int st1[255],st2[255],top1=0,top2=0;
    int ans[255],fd,len[500];
    void dfs(int l,int r){
        if(r-l+1==m){
            for(int i=1,j=l;i<=m;i++,j++){
                // cout<<c[j]<<" "<<b[i]<<endl;
                if(c[j]!=b[i])return;
            }
            fd=1;
            return;
        }
        int re1=c[r],re2=c[r-1];
        c[l-1]=re1^re2;
        ans[r-l+1]=2;
        dfs(l-1,r-2);
        c[r]=re1;c[r-1]=re2;
        if(fd)return;

        re1=c[l],re2=c[l+1];
        c[r+1]=re1^re2;
        ans[r-l+1]=1;
        dfs(l+2,r+1);
        c[l]=re1;c[l+1]=re2;
    }
    void Nakatsu_Shizuru(int C){
        cin>>n>>m;int xorsum=0;
        for(int i=1;i<=n;i++){
            cin>>a[i];xorsum^=a[i];
        }
        for(int i=1;i<=m;i++){
            cin>>b[i];
        }
        if(C<=2){fd=0;
            for(int i=1;i<=n;i++){
                c[i+250]=a[i];
            }
            dfs(251,250+n);
            if(!fd){
                puts("No");
            }
            else{
                cout<<"Yes\n";
                for(int i=n;i>m;i--){
                    cout<<ans[i]<<" ";
                }cout<<"\n";
            }
        }
        else if(C==3){
            if(xorsum==b[1]){
                cout<<"Yes\n";
                for(int i=n;i>m;i--){
                    cout<<2<<" ";
                }cout<<"\n";
            }
            else cout<<"No\n";
        }
        else if(C>=7&&C<=11){
            for(int i=1;i<=n;i++)len[i]=1;
            for(int j=4,i=4,ress=0;j<=m;j++){
                int ccc=0;
                if(ress)ccc=1;
                while(a[i]!=b[j]||ccc){
                    a[i+3]^=a[i]^a[i+1]^a[i+2];
                    i+=3;ress=1;ccc=0;len[i]=len[i-3]+3;
                    if(i>n+1){
                        puts("No");
                        return;
                    }
                }
                if(j==m){
                    if(n==i){
                        
                        puts("Yes");
                        int nowp=n+1,gg=n;
                        for(;nowp>3;){
                            while(len[nowp]>1){
                                nowp-=3;
                                ans[gg--]=2;
                                ans[gg--]=2;
                                ans[gg--]=1;
                            }nowp--;
                        }
                            for(int i=n;i>m;i--)
                            cout<<ans[i]<<" ";
                        cout<<"\n";
                    }
                    else
                    while(1){
                        a[i+3]^=a[i]^a[i+1]^a[i+2];
                        i+=3;len[i]=len[i-3]+3;
                        if(i>n+1){
                            puts("No");
                            return;
                        }
                        
                        if(a[n]==b[m]){
                            puts("Yes");
                            int nowp=n+1,gg=n;
                            for(;nowp>3;){
                                while(len[nowp]>1){
                                    nowp-=3;
                                    ans[gg--]=2;
                                    ans[gg--]=2;
                                    ans[gg--]=1;
                                }nowp--;
                            }
                            for(int i=n;i>m;i--){
                                cout<<ans[i]<<" ";
                            }cout<<"\n";
                        }
                    }
                }
                i++;
            }
        }
        else puts("No");
        return;
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int C,T=1;
    cin>>C>>T;
    while(T--){
        Rewrite::Nakatsu_Shizuru(C);
    }
    return 0;
}