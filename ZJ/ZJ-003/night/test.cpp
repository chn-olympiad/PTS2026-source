#include <bits/stdc++.h>
using namespace std;
mt19937 rnd((random_device())());

vector<int> change(vector<int> arr,int op) {
    if(op==1) {
        arr.push_back(arr[0]^arr[1]);
        reverse(arr.begin(),arr.end());
        arr.pop_back(),arr.pop_back();
        reverse(arr.begin(),arr.end());
    }
    else {
        reverse(arr.begin(),arr.end());
        arr.push_back(arr[0]^arr[1]);
        reverse(arr.begin(),arr.end());
        arr.pop_back(),arr.pop_back();
    }
    return arr;
}

int main() {
    freopen("night.in","w",stdout);
    int T=30;
    printf("0 %d\n",T);
    while(T--) {
        int n=250;
        int V=1000;
        vector<int> a;
        for(int i=0;i<n;i++) a.push_back(rnd()%V);
        int m=rnd()%n+1;
        // m=2;
        vector<int> b=a;
        for(int i=1;i<=n-m;i++) {
            b=change(b,rnd()%2+1);
        }
        printf("%d %d\n",n,m);
        for(int i:a) printf("%d ",i);printf("\n");
        for(int i:b) printf("%d ",i);printf("\n");
    }
    return 0;
}
