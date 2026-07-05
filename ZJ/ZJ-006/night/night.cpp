#include<bits/stdc++.h>
using namespace std;
inline int read(){
    int w=0;char ch=getchar();
    while(!isdigit(ch)) ch=getchar();
    while(isdigit(ch)) w=w*10+ch-'0',ch=getchar();
    return w;
}
const int N=255;
int t,n,m;
int cid;
int a[N],b[N];
int mp[N*3];
int pre[N];
void solve(){
    int fa=0,fb=0;
    for(int i=1;i<=n;i++) fa^=a[i];
    for(int i=1;i<=m;i++) fb^=b[i];
    if(fa!=fb){
        puts("No");
        return;
    }
    if(m==1){
        puts("Yes");
        for(int i=1;i<n;i++) printf("%d ",1);puts("");
        return;
    }

    if(n==m){
        int flag=1;
        for(int i=1;i<=n;i++) flag&=(a[i]==b[i]);
        if(flag){
            puts("Yes");puts("");
        }else{
            puts("No");
        }
        return;
    }
    // puts("OWO");
    // if(cid>=5&&cid<=6){
    //     for(int i=1;i<=n;i++) pre[i]=pre[i-1]^a[i];
    //     int flag=0;
    //     for(int i=1;i<=n&&!flag;i++){
    //         for(int j=i+1;j<=n&&!flag;j++){
    //             if((j-i+1)%3!=1) continue;
    //             if((pre[j]^pre[i-1])!=b[1]) continue;
    //             if((i-1)%3!=2) continue;
    //             flag=1;
    //             puts("Yes");
    //             for(int i=)
    //         }
    //     }
    //     if(!flag){
    //         ;
    //     }
    //     if(!flag){
    //         puts("No");
    //     }
    // }
    if(cid>=7&&cid<=11){
        // puts("CId");
        if((n-m)%3){
            puts("No");
            return;
        }
        if(m==3){
            puts("Yes");
            for(int i=1;i<=(n-m)/3;i++){
                printf("2 1 2 ");
            }
            puts("");
            return;
        }
        int hd=3;
        while(hd+1<m&&a[hd+1]==b[hd+1]) hd++;
        int ed=n,flag=1;
        vector<int> ans;
        for(int i=1;i<=n;i++) pre[i]=pre[i-1]^a[i];
        // for(int i=1;i<=n;i++){
        //     printf("%d %d\n",i,pre[i]^1);
        // }
        for(int i=m;i>hd;i--){
            int lst=ed-4;
            ans.push_back(2);
            ans.push_back(2);
            while(lst>hd&&(i==hd+1||(pre[ed]^pre[lst])!=b[i])){
                lst-=3;
                ans.push_back(2);
                ans.push_back(1);
                ans.push_back(2);
            }
            if((pre[ed]^pre[lst])!=b[i]){
                flag=0;
                break;
            }
            // printf("after %d %d\n",i,ans.size());
            // printf("%d %d %d\n",lst,ed,pre[ed]^pre[lst]);
            ed=lst;
        }
        if(!flag){
            puts("No");
            return;
        }
        puts("Yes");
        for(int i=hd+1;i<=m;i++) ans.push_back(1);
        for(int val:ans) printf("%d ",val);puts("");
        return;
    }
    for(int i=0;i<(1<<(n-m));i++){
        int ql=n+1,qr=n*2;
        for(int j=ql;j<=qr;j++){
            mp[j]=a[j-n];
        }
        for(int j=0;j<(n-m);j++){
            if((i>>j)&1){
                qr-=2;
                mp[--ql]=mp[qr+1]^mp[qr+2];
            }else{
                ql+=2;
                mp[++qr]=mp[ql-1]^mp[ql-2];
            }
        }
        int flag=1;
        for(int j=1;j<=m&&flag;j++) flag&=(b[j]==mp[ql+j-1]);
        if(flag){
            puts("Yes");
            for(int j=0;j<(n-m);j++){
                int val=((i>>j)&1)+1;
                printf("%d ",val);
            }
            puts("");
            return;
        }
    }
    puts("No");
}
main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cid=read();t=read();
    while(t--){
        n=read();m=read();
        for(int i=1;i<=n;i++){
            a[i]=read();
        }
        for(int i=1;i<=m;i++){
            b[i]=read();
        }
        solve();
    }
}