#include<bits/stdc++.h>
using namespace std;
int n,m;
int a[255],b[255];
namespace n16{
    deque<int>qa;
    void solve(){
        assert(n<=16);
        for(int i=0;i<(1<<n-m);i++){
            qa.clear();
            for(int j=1;j<=n;j++)qa.push_back(a[j]);
            for(int j=0;j<n-m;j++){
                if((1<<j)&i){
                    int tmp=qa.front();
                    qa.pop_front();
                    tmp^=qa.front();
                    qa.pop_front();
                    qa.push_back(tmp);
                }
                else{
                    int tmp=qa.back();
                    qa.pop_back();
                    tmp^=qa.back();
                    qa.pop_back();
                    qa.push_front(tmp);
                }
            }
            int fl=1;
            for(int j=1;j<=m;j++){
                if(qa.front()!=b[j])fl=0;
                qa.pop_front();
            }
            if(fl){
                printf("Yes\n");
                for(int j=0;j<n-m;j++)printf("%d ",2-((i>>j)&1));
                printf("\n");
                return;
            }
        }
        printf("No\n");
    }
}
namespace spB{
    int pre[255];
    void solve(){
        for(int i=1;i<=n;i++)pre[i]=pre[i-1]^a[i];
        deque<int>ans;
        int cur=0,fir=0,len=0,pos=4;
        for(int i=4;i<=n;i++){
            cur^=a[i];
            len++;
            // printf("%d %d\n",cur,len);
            if(cur==b[pos] && len%3==1){
                if(len==1 && fir)continue;
                if(pos==m && i<n)continue;
                if(len>1){
                    // printf("len=%d\n",len);
                    fir=1;
                    ans.push_back(1);
                    ans.push_front(2);
                    ans.push_front(2);
                    len-=3;
                    while(len>=3){
                        ans.push_front(1);
                        ans.push_front(2);
                        ans.push_front(2);
                        len-=3;
                    }
                }
                pos++,len=cur=0;
            }
        }
        if(pos==m+1 && len==0){
            printf("Yes\n");
            while(!ans.empty()){
                printf("%d ",ans.front());
                ans.pop_front();
            }
            printf("\n");
        }
        else{
            printf("No\n");
        }
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int cid,Tc;
    scanf("%d%d",&cid,&Tc);
    while(Tc--){
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;i++)scanf("%d",&a[i]);
        for(int i=1;i<=m;i++)scanf("%d",&b[i]);
        if(n<=16)n16::solve();
        else spB::solve();
    }
    return 0;
}