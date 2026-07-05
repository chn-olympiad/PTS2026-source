#include <bits/stdc++.h>

using namespace std;

const int N = 5000;
int n,k;
char s[N];
char a[N];

// s big
bool compareString(int l,int r){
    int index = 0;
    if(r-l+1 <= n){
        for(int i=l;i<=r;i++){
            if(s[index] < a[i]){
                return false;
            }else if(s[index] > a[i]){
                return true;
            }
            index++;
        }
        if(r-l+1 == n){
            return false;
        }else{
            return true;
        }
    }else{
        for(int i=l;i<=l+n-1;i++){
            if(s[index] < a[i]){
                return false;
            }else if(s[index] > a[i]){
                return true;
            }
            index++;
        }
        return false;
        /*
        for(int i=l+n;i<=r;i++){
            if(a[i]=='1'){
                return false;
            }
        }
        */
    }
}

bool checkS(string a){
    if(a.length() != n){
        return false;
    }
    for(int i=0;i<n;i++){
        if(a[i] != s[i]){
            return false;
        }
    }
    return true;
}

int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);

    int c,t;
    scanf("%d%d",&c,&t);
    while(t--){
        scanf("%d%d",&n,&k);
        scanf("%s",&s);
        for(int i=0;i<n;i++){
            a[i]=s[i];
        }
        if(checkS("0")){
            printf("Impossible\n");
        }
        if(c>=4 && c<=6){
            int now = n*(n+1)/2-1;
            if(now > k){
                printf("Impossible\n");
            }else if(now==k){
                printf("%s\n",s);
            }else{
                if((k-now)%(n-1) == 0){
                    int d = (k-now)/(n-1);
                    for(int i=0;i<d;i++){
                        s[n+i]='0';
                    }
                    printf("%s\n",s);
                }else{
                    int d = k-now;
                    int add = n-1;
                    int index = 0;
                    while(d!=0){
                        if(d >= add){
                            d -= add;
                            if(add < n-1){
                                add++;
                            }
                            s[n+index]='0';
                            index++;
                        }else{
                            s[n+index]='1';
                            index++;
                            add = 1;
                        }
                    }
                    printf("%s\n",s);
                }
            }
        }else{
            int num = 0;
            for(int i=0;i<n;i++){
                for(int j=i;j<n;j++){
                    if(compareString(i,j)){
                        num++;
                    }
                }
            }
            if(num>k){
                printf("Impossible\n");
            }else if(num==k){
                printf("%s\n",s);
            }else{
                int t = (k-num)/n;
                for(int i=0;i<t;i++){
                    printf("0");
                }
                printf("%s\n",s);
            }
        }

    }

    return 0;
}
