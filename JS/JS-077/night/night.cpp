#include<bits/stdc++.h>
#define file(x,y) freopen(#x".in","r",stdin),freopen(#y".out","w",stdout)
using namespace std;
namespace sub12{
void solve(){
    int n,m;
    cin>>n>>m;
    vector<int>a(n),b(m);
    for(auto&i:a)cin>>i;
    for(auto&i:b)cin>>i;
    vector<int>v(n-m);
    if(n==m){
        if(a==b)cout<<"Yes\n\n";
        else cout<<"No\n";
    }
    else{
        deque<int>da;
        for(int msk=0;msk<(1<<n-m);msk++){
            for(int i=0;i<n-m;i++)if(msk&(1<<i))v[i]=2;
            else v[i]=1;
            while(da.size())da.pop_back();
            for(auto i:a)da.push_back(i);
            for(int i=0;i<n-m;i++)if(msk&(1<<i)){
                int x=da.back();da.pop_back();
                int y=da.back();da.pop_back();
                da.push_front(x^y);
            }
            else{
                int x=da.front();da.pop_front();
                int y=da.front();da.pop_front();
                da.push_back(x^y);
            }
            bool bl=1;
            for(int i=0;i<m;i++)if(da[i]!=b[i])bl=0;
            if(bl){
                cout<<"Yes\n";
                for(auto i:v)cout<<i<<' ';
                cout<<endl;
                return;
            }
        }
        cout<<"No\n";
    }
}
}
namespace sub3{
void solve(){
    int n,m;
    cin>>n>>m;
    vector<int>a(n),b(m);
    int xsum=0;
    for(auto&i:a)cin>>i,xsum^=i;
    for(auto&i:b)cin>>i;
    if(xsum==b[0]){
        cout<<"Yes\n";
        for(int i=0;i<n-m;i++)cout<<"1 ";
        cout<<endl;
    }
    else cout<<"No\n";
}
}
namespace sub456{
void solve(){
    int n,m;
    cin>>n>>m;
    vector<int>a(n),b(m);
    int xsuma=0,xsumb=0;
    for(auto&i:a)cin>>i,xsuma^=i;
    for(auto&i:b)cin>>i,xsumb^=i;
    if(xsuma==xsumb){
        for(int l=0;l<n;l++)for(int r=l;r<n;r++){
            int xsum=0;
            for(int i=l;i<=r;i++)xsum^=a[i];
            if(xsum==b[0]){
                if(l==0){
                    int len1=r-l+1,len2=n-len1;
                    if(len1%3==1&&len2%3==1){
                        cout<<"Yes\n";
                        while(len1>1){
                            cout<<"1 1 2 ";
                            len1-=3;
                        }
                        while(len2>1){
                            cout<<"2 2 1 ";
                            len2-=3;
                        }
                        cout<<endl;
                        return;
                    }
                    else if(len1%3==2&&len2%3==2){
                        cout<<"Yes\n";
                        while(len1>2){
                            cout<<"1 1 2 ";
                            len1-=3;
                        }
                        while(len2>2){
                            cout<<"2 2 1 ";
                            len2-=3;
                        }
                        cout<<"1 1 ";
                        cout<<endl;
                        return;
                    }
                }
                else if(r==n-1){
                    int len2=r-l+1,len1=n-len2;
                    if(len1%3==2&&len2%3==1){
                        cout<<"Yes\n";
                        while(len1>2){
                            cout<<"1 1 2 ";
                            len1-=3;
                        }
                        while(len2>1){
                            cout<<"2 2 1 ";
                            len2-=3;
                        }
                        cout<<"1 ";
                        cout<<endl;
                        return;
                    }
                    else if(len1%3==1&&len2%3==2){
                        cout<<"Yes\n";
                        while(len1>1){
                            cout<<"1 1 2 ";
                            len1-=3;
                        }
                        while(len2>2){
                            cout<<"2 2 1 ";
                            len2-=3;
                        }
                        cout<<"2 ";
                        cout<<endl;
                        return;
                    }
                }
                else{
                    int len1=l,len2=r-l+1,len3=n-r-1;
                    if(len1%3==2&&len3+1%3==1&&len2%3==1){
                        cout<<"Yes\n";
                        while(len1>2){
                            cout<<"1 1 2 ";
                            len1-=3;
                        }
                        cout<<"1 ";
                        len3++;len1-=2;
                        while(len2>1){
                            cout<<"1 1 2 ";
                            len2-=3;
                        }
                        while(len3>1){
                            cout<<"2 2 1 ";
                            len3-=3;
                        }
                        cout<<endl;
                        return;
                    }
                    else if(len1%3==1&&len3%3==2&&len2%3==1){
                        cout<<"Yes\n";
                        cout<<"2 ";len3-=2;len1++;
                        while(len1>2){
                            cout<<"1 1 2 ";
                            len1-=3;
                        }
                        cout<<"1 ";
                        len3++;len1-=2;
                        while(len2>1){
                            cout<<"1 1 2 ";
                            len2-=3;
                        }
                        while(len3>1){
                            cout<<"2 2 1 ";
                            len3-=3;
                        }
                        cout<<endl;
                        return;
                    }
                    else if(len1%3==0&&len3%3==1&&len2%3==1){
                        cout<<"Yes\n";
                        cout<<"1 2 ";len1--,len3--;
                        while(len1>2){
                            cout<<"1 1 2 ";
                            len1-=3;
                        }
                        cout<<"1 ";
                        len3++;len1-=2;
                        while(len2>1){
                            cout<<"1 1 2 ";
                            len2-=3;
                        }
                        while(len3>1){
                            cout<<"2 2 1 ";
                            len3-=3;
                        }
                        cout<<endl;
                        return;
                    }
                    else if(len1%3==2&&len2%3==2&&len3%3==1){
                        cout<<"Yes\n";
                        while(len1>2){
                            cout<<"1 1 2 ";
                            len1-=3;
                        }
                        cout<<"1 ";
                        len3++;len1-=2;
                        while(len2>2){
                            cout<<"1 1 2 ";
                            len2-=3;
                        }
                        while(len3>2){
                            cout<<"2 2 1 ";
                            len3-=3;
                        }
                        cout<<"1 1 ";
                        cout<<endl;
                        return;
                    }
                    else if(len1%3==1&&len2%3==2&&len3%3==0){
                        cout<<"Yes\n";
                        while(len1>1){
                            cout<<"1 1 2 ";
                            len1-=3;
                        }
                        while(len3>3){
                            cout<<"2 2 1 ";
                            len3-=3;
                        }
                        cout<<"2 1 ";len1--;len3--;
                        while(len2>2){
                            cout<<"1 1 2 ";
                            len2-=3;
                        }
                        cout<<"1 1 ";
                        cout<<endl;
                        return;
                    }
                    else if(len1%3==0&&len2%3==2&&len3%3==2){
                        cout<<"Yes\n";
                        cout<<"1 2 ";
                        len1--;len3--;
                        while(len1>2){
                            cout<<"1 1 2 ";
                            len1-=3;
                        }
                        cout<<"1 ";
                        len3++;len1-=2;
                        while(len2>2){
                            cout<<"1 1 2 ";
                            len2-=3;
                        }
                        while(len3>2){
                            cout<<"2 2 1 ";
                            len3-=3;
                        }
                        cout<<"1 1 ";
                        cout<<endl;
                        return;
                    }
                }
            }
        }
        cout<<"No\n";
    }
    else cout<<"No\n";
}
}
namespace sub7891011{
void solve(){
    int n,m;
    cin>>n>>m;
    vector<int>a(n);
    vector<int>b(m);
    int xsuma=0,xsumb=0;
    for(auto&i:a)cin>>i,xsuma^=i;
    for(auto&i:b)cin>>i,xsumb^=i;
    if(xsuma==xsumb){
        int nowa=0,cnt=0,nowb=3,sum=0;
        bool bl=1;
        vector<int>tmp;
        for(int i=3;i<n;i++){
            nowa^=a[i];
            cnt++;
            if(nowa==b[nowb]){
                if(cnt%3==1){
                    if(nowb==m-1)continue;
                    if(cnt==1&&!bl)continue;
                    else if(cnt>1){
                        bl=0;
                        tmp.push_back(cnt);
                        nowa=0,cnt=0,nowb++;
                    }
                    else if(cnt==1){
                        nowa=0,cnt=0,nowb++;
                    }
                }
            }
        }
        if(nowa==b[nowb]&&nowb==m-1){
            if(cnt%3==1){
                if(cnt==1&&!bl){
                    cout<<"No\n";
                    return;
                }
                else if(cnt>1){
                    bl=0;
                    tmp.push_back(cnt);
                    nowa=0,cnt=0,nowb++;
                }
                else if(cnt==1){
                    nowa=0,cnt=0,nowb++;
                }
            }
            else{
                cout<<"No\n";
                return;
            }
        }
        else{
            cout<<"No\n";
            return;
        }
        cout<<"Yes\n";
        for(int i=tmp.size()-1;i>=0;i--){
            int x=tmp[i];
            while(x>4){
                cout<<"2 2 1 ";
                x-=3;
            }
            cout<<"2 2 ";
        }
        for(int i=0;i<tmp.size();i++)cout<<"1 ";
        cout<<endl;
    }
    else cout<<"No\n";
}
}
int main(){
    file(night,night);
    int c,t;
    cin>>c>>t;
    while(t--){
        if(c==1||c==2)sub12::solve();
        else if(c==3)sub3::solve();
        else if(c>=4&&c<=6)sub456::solve();
        else if(c>=7&&c<=11)sub7891011::solve();
    }
}