#pragma once

template <class T> class Dimension1
{
public:
	int n1;
	T* arr;
	bool owner;
public:
	Dimension1() : n1(0), arr(0), owner(false) { }
	Dimension1(int n1) : arr(0), owner(false) {
		Resize(n1);
	}
	Dimension1(int n1, void* arr) {
		this->n1 = n1;
		this->arr = (T*)arr;
		owner = false;
	}
	Dimension1(const Dimension1& rhs) {
		owner = true;
		this->n1 = rhs.n1;
		arr = new T[n1];
		for (int i = 0; i < n1; i++) arr[i] = rhs.arr[i];
	}
	void Resize(int n1) {
		this->n1 = n1;
		if (owner && arr) delete[] arr;
		if (this->arr && owner) delete[] this->arr;
		arr = new T[n1];
		for (int i = 0; i < n1; i++) arr[i] = 0;
		owner = true;
	}
	~Dimension1() {
		if (owner)
			delete [] arr;
	}
	inline T& operator () (int i) {
		return arr[i];
	}
	T const& operator[](int i) const {
		return arr[i];
	}
	T Min() {
		if (!arr) return (T)0;
		T result = *arr;
		for (int i = 0; i < n1; i++)
			result = (this->arr[i] < result) ? this->arr[i] : result;
		return result;
	}
};

template <class T> class Dimension2
{
public:
	int n1, n2;
	T* arr;
	bool owner;
public:
	Dimension2() : n1(0), n2(0), arr(0), owner(false) { }
	Dimension2(int n1, int n2) : arr(0), owner(false) {
		Resize(n1, n2);
	}
	Dimension2(int n1, int n2, void* arr) : owner(false) {
		this->n1 = n1;
		this->n2 = n2;
		this->arr = (T*)arr;
	}
	void Set(T value) {
		memset(arr, value, n1*n2 * sizeof(T));
	}
	void Resize(int n1, int n2) {
		this->n1 = n1;
		this->n2 = n2;
		if (this->arr && owner) delete[] this->arr;
		this->arr = new T[n1*n2];
		for (int i=0; i < n1*n2; i++) this->arr[i] = 0;
		owner = true;
	}
	~Dimension2() {
		if (owner)
			delete [] arr;
	}
	inline T& operator () (int i, int j) {
		return arr[i + j*n1];
	}
	T Min() {
		if (!arr) return (T)0;
		T result = *arr;
		for (int i = 0; i < n1*n2; i++)
			result = (this->arr[i] < result) ? this->arr[i] : result;
		return result;
	}
};

template <class T> class Dimension3
{
public:
	int n1, n2, n3;
	T* arr;
	bool owner;
public:
	Dimension3() : n1(0), n2(0), n3(0), arr(0), owner(false) { }
	Dimension3(int n1, int n2, int n3) : arr(0), owner(false) {
		Resize(n1, n2, n3);
	}
	Dimension3(int n1, int n2, int n3, void* arr) {
		this->n1 = n1;
		this->n2 = n2;
		this->n3 = n3;
		this->arr = (T*)arr;
		owner = false;
	}
	void Resize(int n1, int n2, int n3) {
		this->n1 = n1;
		this->n2 = n2;
		this->n3 = n3;
		if (this->arr && owner) delete[] this->arr;
		this->arr = new T[n1*n2*n3];
		for (int i=0; i < n1*n2*n3; i++) this->arr[i] = 0;
		owner = true;
	}
	~Dimension3() {
		if (owner)
			delete [] arr;
	}
	inline T& operator () (int i, int j, int k) {
		return arr[i + j*n1 + k*n1*n2];
	}
	inline T& operator () (int ind) {
		int i = ind % n1;
		int j = (ind / n2) % n2;
		int k = (ind / n1*n2);
		return arr[i + j*n1 + k*n1*n2];
	}
	//inline T& operator () (int ind) {
	//	return arr[ind];
	//}
	T Min() {
		if (!arr) return (T)0;
		T result = *arr;
		for (int i = 0; i < n1*n2*n3; i++)
			result = (this->arr[i] < result) ? this->arr[i] : result;
		return result;
	}
	T Max() {
		if (!arr) return (T)0;
		T result = *arr;
		for (int i = 0; i < n1*n2*n3; i++)
			result = (this->arr[i] > result) ? this->arr[i] : result;
		return result;
	}
	void Set(T value) {
		memset(this->arr, 0, n1*n2*n3*sizeof(T));
	}
};

template <class T> class Dimension4
{
public:
	int n1, n2, n3, n4;
	T* arr;
	bool owner;
public:
	Dimension4() : n1(0), n2(0), n3(0), n4(0), arr(0), owner(false) { }
	Dimension4(int n1, int n2, int n3, int n4) : arr(0), owner(false) {
		Resize(n1, n2, n3, n4);
	}
	Dimension4(int n1, int n2, int n3, int n4, void* arr) {
		this->n1 = n1;
		this->n2 = n2;
		this->n3 = n3;
		this->n4 = n4;
		this->arr = (T*)arr;
		owner = false;
	}
	void Resize(int n1, int n2, int n3, int n4) {
		this->n1 = n1;
		this->n2 = n2;
		this->n3 = n3;
		this->n4 = n4;
		if (this->arr && owner) delete[] this->arr;
		this->arr = new T[n1*n2*n3*n4];
		for (int i=0; i < n1*n2*n3*n4; i++) this->arr[i] = 0;
		owner = true;
	}
	~Dimension4() {
		if (owner)
			delete [] arr;
	}
	inline T& operator () (int i, int j, int k, int l) {
		return arr[i + j*n1 + k*n1*n2 + l*n1*n2*n3];
	}
	T Min() {
		if (!arr) return (T)0;
		T result = *arr;
		for (int i = 0; i < n1*n2*n3*n4; i++)
			result = (this->arr[i] < result) ? this->arr[i] : result;
		return result;
	}
	void Set(T value) {
		memset(this->arr, 0, n1 * n2 * n3 * n4 * sizeof(T));
	}
};

template <class T> class Dimension5
{
public:
	int n1, n2, n3, n4, n5;
	T* arr;
	bool owner;
public:
	Dimension5() : n1(0), n2(0), n3(0), n4(0), n5(0), arr(0), owner(false) { }
	Dimension5(int n1, int n2, int n3, int n4, int n5) : arr(0), owner(false) {
		Resize(n1, n2, n3, n4, n5);
	}
	Dimension5(int n1, int n2, int n3, int n4, int n5, void* arr) {
		this->n1 = n1;
		this->n2 = n2;
		this->n3 = n3;
		this->n4 = n4;
		this->n5 = n5;
		this->arr = (T*)arr;
		owner = false;
	}
	void Resize(int n1, int n2, int n3, int n4, int n5) {
		this->n1 = n1;
		this->n2 = n2;
		this->n3 = n3;
		this->n4 = n4;
		this->n5 = n5;
		if (this->arr && owner) delete[] this->arr;
		this->arr = new T[n1*n2*n3*n4*n5];
		//for (int i=0; i < n1*n2*n3*n4*n5; i++) this->arr[i] = 0;
		memset(this->arr, 0, n1*n2*n3*n4*n5 * sizeof(T));
		owner = true;
	}
	~Dimension5() {
		if (owner)
			delete [] arr;
	}
	inline T& operator () (int m, int q, int i, int j, int g) {
		return arr  [m + q*n1 + i*n1*n2 + j*n1*n2*n3 + g*n1*n2*n3*n4];
	}
	T Min() {
		if (!arr) return (T)0;
		T result = *arr;
		for (int i = 0; i < n1*n2*n3*n4*n5; i++)
			result = (this->arr[i] < result) ? this->arr[i] : result;
		return result;
	}
	T Max() {
		if (!arr) return (T)0;
		T result = *arr;
		for (int i = 0; i < n1*n2*n3*n4*n5; i++)
			result = (this->arr[i] > result) ? this->arr[i] : result;
		return result;
	}
	inline T sphereIntegral(int i, int j, int g, double* w) {
		double phi = 0;
		for (int q = 0; q < n2; q++) { //para cada quadrante
			for (int m = 0; m < n1; m++) { //para cada ordenada
				phi += 0.25 * w[m] * (*this)(m, q, i, j, g);
			}
		}
		return phi;
	}
	void Set(T value) {
		memset(this->arr, 0, n1 * n2 * n3 * n4 * n5 * sizeof(T));
	}
};

template <class T> class Array5 //melhor tempo 5.4 seg (nm, 4, ny, nx, ng)
{
public:
	int n1, n2, n3, n4, n5;
	T* arr;
	bool owner;
public:
	Array5() : n1(0), n2(0), n3(0), n4(0), n5(0), arr(0), owner(false) { }
	Array5(int n1, int n2, int n3, int n4, int n5) {
		Resize(n1, n2, n3, n4, n5);
	}
	Array5(int n1, int n2, int n3, int n4, int n5, void* arr) {
		this->n1 = n1;
		this->n2 = n2;
		this->n3 = n3;
		this->n4 = n4;
		this->n5 = n5;
		this->arr = (T*)arr;
		owner = false;
	}
	void Resize(int n1, int n2, int n3, int n4, int n5) {
		this->n1 = n1;
		this->n2 = n2;
		this->n3 = n3;
		this->n4 = n4;
		this->n5 = n5;
		if (this->arr && owner) delete[] this->arr;
		this->arr = new T[n1*n2*n3*n4*n5];
		for (int i = 0; i < n1*n2*n3*n4*n5; i++) this->arr[i] = 0;
		owner = true;
	}
	~Array5() {
		if (owner)
			delete[] arr;
	}
	inline T& operator () (int i, int j, int k, int l, int m) {
		return arr[i + j*n1 + k*n1*n2 + l*n1*n2*n3 + m*n1*n2*n3*n4];
	}
};

