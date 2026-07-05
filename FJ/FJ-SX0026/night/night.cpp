#include <bits/stdc++.h>
using namespace std;
//#define int long long
namespace qwq{
	const int N=305;
    int a[N],b[N],sum[N],n,m;
    int w[N*3],l,r;
    bool subtaskB(){
        for(int i=1;i<=3;++i){
            if(a[i]!=1) return 0;
        }
        for(int i=4;i<=n;++i){
            if(a[i]%2!=0) return 0;
        }
        for(int i=1;i<=3;++i){
            if(b[i]!=1) return 0;
        }
        for(int i=4;i<=m;++i){
            if(b[i]%2!=0) return 0;
        }
        return 1;
    }
    struct Node{
        int o,prei,preq;
        Node(){}
        Node(int o_,int prei_,int preq_):o(o_),prei(prei_),preq(preq_){}
    };
    Node f[N][N][2];
	signed main(){
        int cid,t;
        cin >> cid >> t;
        while(t--){
            cin >> n >> m;
            for(int i=1;i<=n;++i) cin >> a[i];
            for(int i=1;i<=m;++i) cin >> b[i];
            for(int i=1;i<=n;++i) sum[i]=sum[i-1]^a[i];
            if(n<=16&&m<=16){
                for(int i=0;i<(1<<(n-m));++i){
                    l=N,r=N-1;
                    for(int j=1;j<=n;++j) w[++r]=a[j];
                    for(int j=0;j<n-m;++j){
                        if(i&(1<<j)){
                            int x=w[r]^w[r-1];
                            r-=2;
                            w[--l]=x;
                        }
                        else{
                            int x=w[l]^w[l+1];
                            l+=2;
                            w[++r]=x;
                        }
                    }
                    bool flag=1;
                    for(int j=1;j<=m;++j){
                        if(w[j+l-1]!=b[j]){
                            flag=0;
                            break;
                        }
                    }
                    if(flag){
                        cout << "Yes\n";
                        for(int j=0;j<n-m;++j){
                            cout << (i&(1<<j)?2:1) << ' ';
                        }
                        cout << '\n';
                        goto QwQ;
                    }
                }
                cout << "No\n";
            }
            else if(n==m){
                bool flag=1;
                for(int i=1;i<=n;++i){
                    if(a[i]!=b[i]){
                        flag=0;
                        break;
                    }
                }
                if(flag){
                    cout << "Yes\n";
                    cout << '\n';
                }
                else{
                    cout << "No\n";
                }
            }
            else if(m==1){
                int x=0;
                for(int i=1;i<=n;++i) x^=a[i];
                if(x==b[1]){
                    cout << "Yes\n";
                    for(int i=1;i<n;++i) cout << 1 << ' ';
                    cout << '\n';
                }
                else{
                    cout << "No\n";
                }
            }
            else if(m==2){
                int op[3][3]={{0,2,1},{1,0,2},{2,1,0}};
                for(int mid1=0;mid1<=n;++mid1){
                    for(int mid2=mid1;mid2<=n;++mid2){
                        int l1=mid1;
                        int l2=mid2-mid1;
                        int l3=n-mid2;
                        if(!op[l1%3][l3%3]||!op[l2%3][0]) continue;
                        int x=sum[mid1]^sum[mid2]^sum[n],y=sum[mid1]^sum[mid2];
                        if(op[l1%3][l3%3]==2) swap(x,y);
                        if(op[l2%3][0]==2) swap(x,y);
                        if(x==b[1]&&y==b[2]){
                            cout << "Yes\n";
                            while(l1+l3>=2||l2>=2){
                                if(l1>=2){
                                    cout << 1 << ' ';
                                    l1-=2;
                                    l3+=1;
                                }
                                else if(l3>=2){
                                    cout << 2 << ' ';
                                    l3-=2;
                                    l1+=1;
                                }
                                else if(l1==0){
                                    l1=l2;
                                    l2=l3;
                                    l3=0;
                                }
                                else{
                                    l3=l2;
                                    l2=l1;
                                    l1=0;
                                }
                            }
                            cout << '\n';
                            goto QwQ;
                        }
                    }
                }
                cout << "No\n";
            }
            else if(subtaskB()){
                f[0][0][0]=Node(1,-1,0);
                for(int i=1;i<=n;++i){
                    for(int k=1;k<=m;++k){
                        for(int q=0;q<=1;++q){
                            f[i][k][q]=Node(0,0,0);
                        }
                    }
                    for(int j=i-1;j>=0;j-=3){
                        int x=sum[i]^sum[j];
                        if(j==i-1){
                            for(int k=max(1,m-(n-i));k<=min(i,m);++k){
                                if(f[i][k][0].o) continue;
                                if(x==b[k]&&f[j][k-1][0].o){
                                    f[i][k][0]=Node(1,j,0);
                                }
                            }
                        }
                        else{
                            for(int k=max(1,m-(n-i));k<=min(i,m);++k){
                                if(f[i][k][1].o) continue;
                                if(x==b[k]&&f[j][k-1][0].o){
                                    f[i][k][1]=Node(1,j,0);
                                }
                                if(x==b[k]&&f[j][k-1][1].o){
                                    f[i][k][1]=Node(1,j,1);
                                }
                            }
                        }
                    }
                }
                if(f[n][m][1].o){
                    int i=n,k=m,q=1;
                    vector<int> vec;
                    while(i!=0){
                        int prei=f[i][k][q].prei;
                        int preq=f[i][k][q].preq;
                        vec.push_back(i-prei);
                        i=prei;
                        k=k-1;
                        q=preq;
                    }
                    reverse(vec.begin(),vec.end());
//                    for(int k:vec) cout << k << ' ';
//                    cout << '\n';
                    vector<int> vec2;
                    cout << "Yes\n";
                    while(!vec.empty()){
                        int l1=0,l2=vec.back();
                        vec.pop_back();
                        if(l2==1) continue;
                        while(l2){
                            if(l2>=2){
                                cout << 2 << ' ';
                                l2-=2;
                                l1+=1;
                            }
                            else if(l1>=2){
                                cout << 1 << ' ';
                                l1-=2;
                                l2+=1;
                            }
                        }
                        vec2.push_back(l1);
                    }
                    while(!vec2.empty()){
                        int l1=vec2.back(),l2=0;
                        vec2.pop_back();
                        while(l1+l2>=2){
                            if(l2>=2){
                                cout << 2 << ' ';
                                l2-=2;
                                l1+=1;
                            }
                            else if(l1>=2){
                                cout << 1 << ' ';
                                l1-=2;
                                l2+=1;
                            }
                        }
                    }
                    cout << '\n';
                }
                else{
                    cout << "No\n";
                }
//                cout << "awa\n";
            }
            QwQ:;
        }
		return 0;
	}
}
signed main(){
//    cout << sizeof(qwq::pre)+sizeof(qwq::ch)+sizeof(qwq::ri)+sizeof(qwq::ans)+sizeof(qwq::q) << endl;
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    std::ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    return qwq::main();

    return 0;
}
