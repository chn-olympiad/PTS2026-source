#include <cstdio>
#define filename "string"
#define isfileio 1
#define method 1
#define setdebug 0
#if isfileio
#define begin_proc() freopen(filename ".in", "r", stdin); freopen(filename ".out", "w", stdout)
#define end_proc() fclose(stdin); fclose(stdout); return 0
#else
#define begin_proc()
#define end_proc() return 0
#endif
#if method == 1
unsigned char buf[204], *s = buf + 1llu;
unsigned cost0[62753];
unsigned c, t, n, k;
unsigned maxlen, reallen;
bool dfs(unsigned head, unsigned tail, unsigned sum){
	if (sum > k){
		return true;
	}
	if (sum == k){
		maxlen = tail - head;
		for (unsigned i = 16u; head < tail; ++i, ++head){
			buf[i] = buf[head];
		}
		return false;
	}
	if (tail - head < maxlen){
		unsigned add = 0u;
		buf[--head] = '0';
		for (unsigned j = 0u; j + 1u < n; ++j){
			if (c[head + j] < c[j]){
				add += tail - (head + j);
				break;
			}
			if (c[head + j] > c[j]){
				break;
			}
			++add;
		}
		if (dfs(head, tail, sum + add)){
			buf[head] = '1';
			for (unsigned j = add = 0u; j + 1u < n; ++j){
				if (c[head + j] < c[j]){
					add += tail - (head + j);
					break;
				}
				if (c[head + j] > c[j]){
					break;
				}
				++add;
			}
			if (dfs(head++, tail, sum + add)){
				buf[tail] = '0';
				add = 0u;
				for (unsigned i = head; i <= tail - n; ++i){
					for (unsigned j = 0u; j < n; ++j){
						if (c[head + j] < c[j]){
							++add;
							break;
						}
						if (c[head + j] > c[j]){
							break;
						}
					}
				}
				for (unsigned i = tail - n + 1u; i < tail; ++i){
					for (unsigned j = 0u; i + j < tail; ++j){
						if (c[head + j] < c[j]){
							break;
						}
						if (c[head + j] > c[j]){
							--add;
							break;
						}
					}
					++add;
				}
				if (dfs(head, tail + 1, sum + add)){
					buf[tail] = '1';
					dfs(head, tail + 1, sum + add);
				}
			}
		}
	}
	return false;
}
void baoli(){
	while (t--){
		maxlen = 15u;
		reallen = 0u;
		scanf("%u%u", &n, &k);
		unsigned sum = n - 1u;
		fread(buf, 1llu, n + 1llu, stdin);
		for (unsigned i = n; i--; ){
			buf[i | 128u] = c[i];
		}
		for (unsigned i = 1u; i < n; ++i){
			for (unsigned j = 0u; i + j < n; ++j){
				if (c[i + j] < c[j]){
					sum += n - (i + j);
					break;
				}
				if (c[i + j] > c[j]){
					break;
				}
				++sum;
			}
		}
		dfs(128u, n | 128u, sum);
		if (reallen){
			fwrite(buf + 16llu, 1llu, reallen, stdout);
			putchar(10);
		}
		else{
			fwrite("Impossible\n", 1llu, 11llu, stdout);
		}
	}
}
void pianfenA(){
	baoli();
}
void pianfenB(){
	for (unsigned i = 1u; i < 62753u; ++i){
		cost0[i] = 998244353u;
	}
	for (unsigned i = 1u, k = 1u; i < 251u; k += ++i){
		for (unsigned j = k; j < 62753u; ++j){
			if (cost0[j] > cost0[j - k] + i + 1u){
				cost0[j] = cost0[j - k] + i + 1u;
			}
		}
	}
	while (t--){
		scanf("%u%u", &n, &k);
		unsigned sum = 0u, l = n * (n - 1u);
		fread(buf, 1llu, n + 1llu, stdin);
		sum += (n - 1u) * (n + 2u) >> 1u;
		if (sum > k || n < 2u){
			fwrite("Impossible\n", 1llu, 11llu, stdout);
			continue;
		}
		fwrite(s, 1llu, n, stdout);
		k -= sum;
		while (k >= l){
			fwrite(s, 1llu, n, stdout);
			k -= l;
		}
		if (sum = k / (n - 1u)){
			if (sum > 1u){
				fwrite(s, 1llu, sum - 1u, stdout);
				k -= (sum - 1u) * (n - 1u);
			}
			if (cost0[k + 1u - n] < cost0[k]){
				putchar(48);
				k += 1u - n;
			}
		}
		while (k){
			putchar(49);
			for (unsigned i = 2u, f = 3u; ; f += ++i){
				if (f > k){
					fwrite(s, 1llu, i - 1llu, stdout);
					k += i - f;
					break;
				}
			}
		}
		putchar(10);
	}
}
void pianfenC(){
	while (t--){
		scanf("%u%u", &n, &k);
		unsigned sum = 0u, l = n * (n - 1u);
		fread(buf, 1llu, n + 1llu, stdin);
		for (unsigned i = 1u; i < n; ++i){
			sum += i * (n + 1u - i);
		}
		if (sum > k){
			fwrite("Impossible\n", 1llu, 11llu, stdout);
			continue;
		}
		fwrite(s, 1llu, n, stdout);
		k -= sum;
		while (k >= l){
			fwrite(s, 1llu, n, stdout);
			k -= l;
		}
	}
}
void pianfenD(){
	while (t--){
		scanf("%u%u", &n, &k);
		fread(buf, 1llu, n + 1llu, stdin);
	}
}
int main(){
	begin_proc();
	scanf("%u%u", &c, &t);
	if (c < 4u){
		pianfenA();
	}
	else if(c < 7u){
		pianfenB();
	}
	else if(c < 10u){
		pianfenC();
	}
	else if(c < 13u){
		pianfenD();
	}
	else{
		baoli();
	}
	end_proc();
}
#endif