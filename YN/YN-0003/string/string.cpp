#include <bits/stdc++.h>
using namespace std;
typedef int ll;
ll Tid,T,n,m,minn;
string str,ans;
set<string>st;
void dfs(string s,ll x){
    if (minn<=s.size() || x<0 || s.size()>15){
        return;
    }
    if (!x){
        ans=s;
        minn=ans.size();
        return;
    }
    if (st.find(s)!=st.end()){
        return;
    }
    st.insert(s);
    ll y=x;
    string s1,s2;
    s1="0"+s;
    for (ll i=0;i<str.size();i++){
        if (s1[i]<str[i]){
            y-=s1.size()-i;
            break;
        }else if (s1[i]>str[i]){
            break;
        }else{
            y--;
            if (i==str.size()-1){
                y++;
            }
        }
    }
    dfs(s1,y);
    s1="1"+s;
    y=x;
    for (ll i=0;i<str.size();i++){
        if (s1[i]<str[i]){
            y-=s1.size()-i;
            break;
        }else if (s1[i]>str[i]){
            break;
        }else{
            y--;
            if (i==str.size()-1){
                y++;
            }
        }
    }
    dfs(s1,y);
    y=x;
    s1=s+"0";
    s2="";
    for (ll i=s1.size()-1;i>=0;i--){
        s2=s1[i]+s2;
        y-=(s2<str);
    }
    s2="";
    dfs(s1,y);
    y=x;
    s1=s+"1";
    for (ll i=s1.size()-1;i>=0;i--){
        s2=s1[i]+s2;
        y-=(s2<str);
    }
    dfs(s1,y);
}

void d(string s,ll x,ll len){
    if (x<0){
        return;
    }
    if (s.size()>str.size()+12 || len+s.size()>=minn){
        return;
    }
    if (!x){
        ans="";
        for (ll i=1;i<=len;i++){
            ans+="0";
        }
        ans+=s;
        minn=ans.size();
        return;
    }
    ll y=x;
    string s1,s2;
    s1=s+"0";
    s2="";
    for (ll i=s1.size()-1;i>=0;i--){
        s2=s1[i]+s2;
        y-=(s2<str);
    }
    s2="";
    d(s1,y-len,len);
    y=x;
    s1=s+"1";
    for (ll i=s1.size()-1;i>=0;i--){
        s2=s1[i]+s2;
        y-=(s2<str);
    }
    d(s1,y-len,len);
}

int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    //freopen("string2.in","r",stdin);
    //freopen("b.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin >> Tid >> T;
    if (Tid>=4 && Tid<=6){
        while(T--){
            cin >> n >>m;
            cin >> str;
            m-=(str.size()+1)*(str.size())>>1;
            m++;
            if (m<0){
                cout << "Impossible\n";
                continue;
            }
            ans=str;
            while(m>=n-1){
                str+="0";
                m-=n-1;
                if (m>=n-1){
                    ans+="0";
                }
            }
            minn=m+n-1;
            while(m){
                str+="1";
                for (ll i=1;;i++){
                    if (m>=i){
                        str+="0";
                        m-=i;
                    }else{
                        break;
                    }
                }
            }
            while(minn){
                ans+="1";
                for (ll i=1;;i++){
                    if (minn>=i){
                        ans+="0";
                        minn-=i;
                    }else{
                        break;
                    }
                }
            }
            if (ans.size()<str.size()){
                cout << ans << "\n";
            }else{
                cout << str << "\n";
            }
        }
        return 0;
    }
    if (Tid>=7 && Tid<=9){
        while(T--){
            cin >> n >> m;
            cin >> str;
            m-=(str.size()+1)*(str.size())>>1;
            m++;
            if (m<0){
                cout << "Impossible\n";
                continue;
            }
            minn=1e9;
            ans="";
            ll i=0;
            for (i=0;m>=0;i++){
                //d(str,m,i);
                m-=str.size()+i+1;
            }
            for (;i>=0;i--){
                d(str,m,i);
                m+=str.size()+i;
            }
            if (minn==1e9){
                cout << "Impossible\n";
                continue;
            }else{
                cout << ans << "\n";
            }
        }
        return 0;
    }
    while(T--){
        cin >> n >> m;
        cin >> str;
        for (ll i=0;i<str.size();i++){
            string s;
            for (ll u=i;u<str.size();u++){
                s+=str[u];
                if (s<str){
                    m--;
                }
            }
        }
        //m-=(str.size()+1)*(str.size())>>1;
        //m++;
        minn=1e9;
        ans="";
        st.clear();
        dfs(str,m);
        if (minn==1e9){
            cout << "Impossible\n";
        }else{
            cout << ans << "\n";
        }
    }
    return 0;
}
