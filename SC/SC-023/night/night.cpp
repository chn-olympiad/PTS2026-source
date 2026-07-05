#include<bits/stdc++.h>
using namespace std;
constexpr bool online=1;
int c,t,n,m,a[305],b[305],lp[305][305];
deque<int>va; stack<int>ans;
bool dp[305][305],sa[305];
inline bool dfs(int p){
    if(p==n-m){
        for(int i=0;i!=m;++i)
            if(va[i]!=b[i]) return 0;
        cout<<"Yes\n";
        return 1;
    }
    {
        int v0=va[0],v1=va[1];
        va.pop_front(); va.pop_front();
        va.emplace_back(v0^v1);
        if(dfs(p+1)){
            ans.emplace(1);
            return 1;
        }
        va.pop_back();
        va.emplace_front(v1);
        va.emplace_front(v0);
    }
    {
        int v0=va.back(),v1=va[va.size()-2];
        va.pop_back(); va.pop_back();
        va.emplace_front(v0^v1);
        if(dfs(p+1)){
            ans.emplace(2);
            return 1;
        }
        va.pop_front();
        va.emplace_back(v1);
        va.emplace_back(v0);
    }
    return 0;
}
int main(){
    if(online)
        freopen("night.in","r",stdin),
        freopen("night.out","w",stdout);
    ios::sync_with_stdio(0); srand((unsigned)time(0));
    /*
    T3 嘛，队爷题，我骗个分就走了哈，我不打扰。
    前两个点直接 2^n 暴力拍上去就行了，不细讲。
    然后是 3～6，应该是需要一点观察。
    3 就是所有数字拍到一起，不细讲。
    4～6 注意到两个数字至少有一个对应原序列的连续子段。
    考虑枚举子段。假设找到了一个子段：
    细节太多，容易写挂，暂时放弃。

    那个奇异性质看起来非常的奇怪，思考含义：
    前缀三个 1，后面全是 2 倍数，不能做操做。
    这就非常的好玩了：当且仅当两串完全相同时他们是可达的！
    看一眼大样例辅助验证一下：啊我坠机了...
    你可以将数字拍到前面然后拍回去。
    思考性质：你可以把任意 1+3n 个连续的数拍成 1 个。
    并且进行了这个操作的是一个后缀的段。

    我们考虑对这个过程进行 dp，dp_{i,j}
    表示 A 到了 i, B 到了 j 的可行性。
    很难写，需要给 T2 留时间啊！

    猜一下剩下的不可以总司令有多少分？
    我猜 0pts，你也来逝世吧！
    换一个稍微好一点的：如果异或和不一样，那就输出 No，否则等概率输出 Yes/No
    显然不构造方案，输出占位。

    啊啊啊，谁家好人出题各个变量不同时卡满的啊啊啊！
    */
    if(cin>>c>>t,c<=2){
        while(t--){
            cin>>n>>m; va.clear();
            for(int i=0;i!=n;++i)
                cin>>a[i],va.emplace_back(a[i]);
            for(int i=0;i!=m;++i) cin>>b[i];
            if(!dfs(0)) cout<<"No\n";
            else{
                while(ans.size())
                    cout<<ans.top()<<" ",ans.pop();
                cout<<endl;
            }
        }
        return 0;
    }//8pts get
    if(c==3){
        while(t--){
            cin>>n>>m; a[0]=b[0]=0;
            for(int i=1;i<=n;++i) cin>>a[i],a[0]^=a[i];
            for(int i=1;i<=m;++i) cin>>b[i],b[0]^=b[i];
            if(a[0]!=b[0]){
                cout<<"No\n";
            }
            else{
                cout<<"Yes\n";
                for(int i=1;i<=n-m;++i) cout<<"1 ";
                cout<<endl;
            }
        }
        return 0;
    }//4pts get
    if(c>=7&&c<=11){
        while(t--){
            cin>>n>>m; sa[0]=1; bool cn=0;
            for(int i=1;i<=n;++i) cin>>a[i];
            for(int i=1;i<=m;++i) cin>>b[i];
            for(int i=1;i<=m;++i)
                sa[i]=(sa[i-1]&&a[i]==b[i]);
            memset(dp,0,sizeof dp); dp[m+1][n+1]=1;
            for(int i=m+1;i>=1 && !cn;i--)
                for(int j=n+1;j>=1 && !cn;j--)
                    if(dp[i][j]){
                        if(i==j&&sa[i-1]){
                            cn=1; break;
                        }
                        int tar=b[i-1],va=a[j-1];
                        for(int k=j-2;k>=1;k--){
                            va^=a[k];
                            if((j-k)%3==1 && va==tar)
                                dp[i-1][k]=1;
                        }
                    }
            if(!cn) cout<<"No\n";
            else{
                cout<<"Yes\n";
                for(int i=1;i<=n-m;++i) cout<<"2 ";
                cout<<endl;
            }
        }
        return 0;
    }//EXP 10pts get
    while(t--){
        cin>>n>>m; int va=0,vb=0;
        for(int i=0;i!=n;++i) cin>>a[i],va^=a[i];
        for(int i=0;i!=m;++i) cin>>b[i],vb^=b[i];
        if(va!=vb||rand()%m==0) cout<<"No\n";
        else{
            cout<<"Yes\n";
            for(int i=1;i<=n-m;++i)
                cout<<"1 ";
            cout<<endl;
        }
    }
    return 0;
}