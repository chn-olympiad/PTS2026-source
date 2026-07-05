#include <bits/stdc++.h>
using namespace std;
//#define int long long
namespace qwq{
	const int N=205,K=3005,sK=85,M=N*K*sK*2,mod=998244353;
	int pre[M],ch[M][2];
	bitset<M> ri;
    char s[N];
    int n,k,sk,nxt[N],len[N];
    int tot;
    int T;
    char ans[N*K];
    int ansl;
    struct Q{
        int a[M];
        int l,r;
        void clear(){
            l=1,r=0;
        }
        bool empty(){
            return l>r;
        }
        void push(int x){
            a[++r]=x;
        }
        void pop(){
            ++l;
        }
        int front(){
            return a[l];
        }
    }q;
    int f(int i,int j,int o,int q){
        return i<=n&&j<=sk&&o<=k?((i*sk+j)*(k+1)+o)*2+q+1:0;
    }
    void bfs(int S){
        memset(pre,0,sizeof(int)*(f(n,sk,k,1)+5));
        pre[S]=S;
        q.clear();
        q.push(S);
        while(!q.empty()){
            int u=q.front();
            if(ri[u]){
                T=u;
                return;
            }
            q.pop();
            for(int o=0;o<=1;++o){
                int v=ch[u][o];
                if(v&&!pre[v]){
                    pre[v]=u;
                    q.push(v);
                }
            }
        }
    }
	signed main(){
        int cid,t;
        cin >> cid >> t;
        while(t--){
            cin >> n >> k;
            sk=3;
            while((sk-3)*(sk-3)<=k*2) ++sk;
            cin >> s;
            for(int i=n;i>=1;--i) s[i]=s[i-1];
            s[n+1]=0;
            nxt[0]=nxt[1]=0;
            len[1]=1;
            for(int i=2;i<=n;++i){
                nxt[i]=nxt[i-1];
                while(nxt[i]&&s[nxt[i]+1]!=s[i]) nxt[i]=nxt[nxt[i]];
                if(s[nxt[i]+1]==s[i]) ++nxt[i];
                len[i]=len[nxt[i]]+1;
            }
            --len[n];
//            cout << len[1] << " " << len[2] << " " << len[3] << endl;
            for(int i=0;i<=n;++i){
                int to0=i;
                while(to0&&s[to0+1]!='0') to0=nxt[to0];
                if(s[to0+1]=='0') ++to0;
                int to1=i;
                while(to1&&s[to1+1]!='1') to1=nxt[to1];
                if(s[to1+1]=='1') ++to1;
                int t=i,d0=0;
                while(t) d0+=(t<n&&s[t+1]!='0'),t=nxt[t];
                d0+=(s[t+1]!='0');
//                cout << i << " " << to0 << " " << d0 << " " << to1 << endl;
                for(int j=0;j<=sk;++j){
                    int L=max(0,j-3);
                    L=L*L/2;
                    int R=k-j;
                    if(L<=R){
                        for(int o=L;o<=R;++o){
                            for(int q=0;q<=1;++q){
                                ch[f(i,j,o,q)][0]=f(to0,j+d0,o+len[to0]+j+d0,q||to0==n);
                                ch[f(i,j,o,q)][1]=f(to1,j,o+len[to1]+j,q||to1==n);
                            }
                        }
                    }
                    if(R<k){
                        for(int o=R+1;o<=k;++o){
                            for(int q=0;q<=1;++q){
                                ch[f(i,j,o,q)][0]=0;
                                ch[f(i,j,o,q)][1]=0;
                            }
                        }
                    }
                }
            }
            ri.reset();
            for(int i=0;i<=n;++i){
                for(int j=0;j<=sk;++j){
                    ri[f(i,j,k,1)]=1;
                }
            }
            int S=f(0,0,0,0);
            T=0;
            bfs(S);
            if(T){
                ansl=0;
                int u=T;
                while(u!=S){
                    int t=pre[u];
                    ans[++ansl]=(ch[t][0]==u?'0':'1');
                    u=t;
                }
                reverse(ans+1,ans+1+ansl);
                for(int i=1;i<=ansl;++i) cout << ans[i];
                cout << '\n';
//                int cnt=0;
//                for(int l=1;l<=ansl;++l){
//                    for(int r=l;r<=ansl;++r){
//                        cnt+=(string(ans+l,ans+r+1)<string(s+1,s+1+n));
//                    }
//                }
//                cout << k << ' ' << cnt << '\n';
            }
            else{
                cout << "Impossible\n";
            }
//            cout << flush;
        }
		return 0;
	}
}
signed main(){
//    cout << sizeof(qwq::pre)+sizeof(qwq::ch)+sizeof(qwq::ri)+sizeof(qwq::ans)+sizeof(qwq::q) << endl;
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    std::ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    return qwq::main();

    return 0;
}
