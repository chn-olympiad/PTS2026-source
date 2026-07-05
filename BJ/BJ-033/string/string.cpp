#include<bits/stdc++.h>
using namespace std;
int n,k;
int a[1005];
int b[1005];
int jd=0,cnt0=0;
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int C,T;
    cin>>C>>T;
    while(T--){
        memset(a,0,sizeof(a));
        cin>>n>>k;
        for(int i=1;i<=n;i++){
            char c;
            cin>>c;
            a[i]=c-'0';
            if(a[i]==0){
                cnt0++;
                if(jd==1)jd=2;
            }else{
                if(jd==0)jd=1;
            }
        }
        if(1){
            //2^n
            bool fin=0;
            for(int ans=1;ans<=15;ans++){
                for(int kk=0;kk<(1<<ans);kk++){
                    for(int i=1;i<=ans;i++){
                        b[i]=(kk>>(i-1))&1;
                    }
                    int cnt=0;
                    for(int l=1;l<=ans;l++){
                        for(int r=l;r<=ans;r++){
                            int ok=-114514;
                            for(int k=1;k<=n&&k+l-1<=r;k++){
 //                                   cout<<l<<" "<<r<<" "<<k<<" "<<a[k]<<" "<<b[k+l-1]<<endl;
                                if(a[k]>b[k+l-1]){ok=1;break;}
                                if(a[k]<b[k+l-1]){ok=0;break;}
                            }
                            if(ok==-114514){
                                if(r-l+1<n)ok=1;
                                else ok=0;
                            }
                            cnt+=ok;
                        }
                    }
//                        for(int i=1;i<=ans;i++)cout<<b[i];
//                        cout<<" L-- "<<cnt<<endl;
                    if(cnt==k){
                        bool ok=0;
                        for(int i=1;i+n-1<=ans;i++){
                            bool ok2=1;
                            for(int k=1;k<=n;k++){
                                if(a[k]!=b[i+k-1])ok2=0;
                            }
                            ok|=ok2;
                        }
                        if(!ok)continue;
                        for(int i=1;i<=ans;i++)cout<<b[i];
                        cout<<endl;
                        fin=1;
                        break;
                    }
                }
                if(fin)break;
            }
            if(!fin){
                cout<<"Impossible"<<endl;
            }
        }
    }
    return 0;
}
