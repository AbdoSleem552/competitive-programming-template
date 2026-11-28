const int N = 1e5 + 5, LOGN = 17;
ll bit[N];
int n;

void add(int i, ll v) {
    for (; i <= n; i += i & -i)
        bit[i] += v;
}

ll get(int i) {
    ll sum = 0;
    for (; i > 0; i -= i & -i)
        sum += bit[i];
    return sum;
}

ll get(int l, int r) {
    return get(r) - get(l - 1);
}

// Finds the first position where the prefix sum is >= v
int bit_search(ll v)
{
	ll sum = 0;
	int pos = 0;
	
	for(int i = LOGN; i >= 0; i--)
	{
		if(pos + (1 << i) < N && sum + bit[pos + (1 << i)] < v)
		{
			sum += bit[pos + (1 << i)];
			pos += (1 << i);
		}
	}

	return pos + 1; // +1 because 'pos' will have position of largest value less than 'v'
}
