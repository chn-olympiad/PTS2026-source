#include<bits/stdc++.h>
#define int long long
using namespace std;

deque <int> a;
deque <int> b;
deque <int> tmp;
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);

    int _,T; cin>>_>>T;

    while(T--){
        int n,m; cin>>n>>m;
        a.clear(); b.clear();

        int ida,idb; ida=idb=0;
        for(int i=1;i<=n;i++){
            int x; cin>>x;
            a.push_back(x);
            ida^=x;
        }

        for(int i=1;i<=m;i++){
            int x; cin>>x;
            b.push_back(x);
            idb^=x;
        }

        if(ida!=idb){
            cout<<"No\n";
            continue;
        }

        if(m==1){
            cout<<"Yes\n";
            for(int i=1;i<=n-1;i++){
                cout<<1<<" ";
            }
            cout<<endl;
            continue;
        }

        int len; len=n-m;

        int okok; okok=0;
        for(int i=0;i<(1<<len);i++){
            tmp=a;
            for(int j=0;j<len;j++){
                if(i&(1<<j)){
                    int x; x=tmp.back(); tmp.pop_back();
                    x^=tmp.back(); tmp.pop_back();
                    tmp.push_front(x);
                }
                else{
                    int x; x=tmp.front(); tmp.pop_front();
                    x^=tmp.front(); tmp.pop_front();
                    tmp.push_back(x);
                }
            }

            if(tmp==b){
                cout<<"Yes\n";
                for(int j=0;j<len;j++){
                    if(i&(1<<j)){
                        cout<<"2 ";
                    }
                    else{
                        cout<<"1 ";
                    }
                }
                cout<<endl;
                okok=1;
                break;
            }
        }

        if(!okok){
            cout<<"No\n";
        }
    }
}

/*
Tell me, what scares you?
=====
All I'm left with is your reminiscences.
Take me to where you are, won't you?
Till then, I'll keep, struggling.
Curse of justice, you don't know.
PURE MEMORY 10,002,221
*/
