#ifndef QUADRATIC_H_
#define QUADRATIC_H_

#include <string>
#include <sstream>

template <class Key, class Value>
class Quadratic {
private:
	unsigned int (*func) (const Key);
	unsigned int size;
	unsigned int count;

	Key *keys;
	Key initialValue;
	Value *values;

	long indexOf(const Key) const;

public:
	Quadratic(unsigned int, Key, unsigned int (*f) (const Key));
	~Quadratic();
	bool put(Key, Value);
	Value get(const Key) const;
	std::string toString() const;
};

template <class Key, class Value>
Quadratic<Key, Value>::Quadratic(unsigned int sze, Key init, unsigned int (*f) (const Key)) {
	size = sze;
	initialValue = init;
	func = f;
	count = 0;

	keys = new Key[size];
	for (unsigned int i = 0; i < size; i++) {
		keys[i] = init;
	}
	values = new Value[size]();
}

template <class Key, class Value>
Quadratic<Key, Value>::~Quadratic() {
	delete [] keys;
	delete [] values;
	keys = 0;
	values = 0;
	size = 0;
	count = 0;
	func = 0;
}

// Sondeo cuadrático: posición = (inicio + j^2) % size
template <class Key, class Value>
long Quadratic<Key, Value>::indexOf(const Key k) const {
	unsigned int start = func(k) % size;

	for (unsigned long j = 0; j < size; j++) {
		unsigned int i = (start + j * j) % size;
		if (keys[i] == k) {
			return i;
		}
		if (keys[i] == initialValue) {
			return -1;   
		}
	}
	return -1;
}

template <class Key, class Value>
bool Quadratic<Key, Value>::put(Key k, Value v) {
	if (count >= size) {
		return false;
	}

	unsigned int start = func(k) % size;

	for (unsigned long j = 0; j < size; j++) {
		unsigned int i = (start + (j * j)) % size;
		if (keys[i] == k) {          
			values[i] = v;
			return true;
		}
		if (keys[i] == initialValue) { 
			keys[i] = k;
			values[i] = v;
			count++;
			return true;
		}
	}
	return false;
}

template <class Key, class Value>
Value Quadratic<Key, Value>::get(const Key k) const {
	long pos = indexOf(k);
	if (pos != -1) {
		return values[pos];
	}
    else{
        return -1;
    }
}

template <class Key, class Value>
std::string Quadratic<Key, Value>::toString() const {
	std::stringstream aux;

	for (unsigned int i = 0; i < size; i++) {
		if (!(keys[i] == initialValue)) {
			aux << "(" << i << " " << keys[i] << " : " << values[i] << ") ";
		}
	}
	return aux.str();
}

#endif /* QUADRATIC_H_ */
