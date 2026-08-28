#include <iostream>

class Box {
	private:
		int			*_data;
		const int	_id;

	public:
		// 1. default constructor
		Box() {
			_data = new int(0);
			// * :: is called scope resolution operator
			std::cout << "Box born\n";
		}

		/*
		the steps:
		1. Memory for Contact is allocated
		2. Member variables are constructed (in declaration order) - controlled via initializer list
		3. Constructor body runs
		4. Constructor returns
		Notes:
		- it needs to be ran on const member / reference member
		- for class with no default ctor (rmb the behavior where defining a ctor will replace default ctor) - see Car-Engine example.
		*/
		Box(int *data, int id) : _id(id) {}

		// 2. copy constructor. called when: Box b2(b1); OR Box b2 = b1;
		// note: without taking as ref, i.e. pass by value - it will goes into infinite loop trying to copy itself
		// also, the new instance's memory location is carved at the moment `Box b2(b1)` for b2.
			// Hence, this copy ctor merely runs on the storage to turn it into a valid class instance.
			// similarly, if we copy with `Box new_box = new Box(old_box)`, this ctor is ran from the heap
		Box(const Box &other) {
			// note, we dereferencing ._data field, not the Box-typed.
			_data = new int(*other._data);  // DEEP copy to a new memory
			std::cout << "Box copied\n";
		}

		// 3. Copy assignment. called when: b2 = b1; (b2 already exists)
		Box &operator=(const Box &other) {
			// rmb that we are not comparing the content (box instance), but
			// comparing the memory address
			if (this != &other) {
				delete _data;
				_data = new int(*other._data);
			}
			return *this;
		}

		// 4. Destructor
		~Box() {
			delete _data;
			std::cout << "Box destroyed\n";
		}
};

class Engine
{
	public:
		Engine(int cylinders);  // this will remove default ctor
};

class Car
{
	private:
		Engine _engine;
	public:
		Car(int cyl)
		{
			// ! error when building _engine member without default ctor -> Engine() doesnt exist
			_engine = Engine(cyl); // this line itself is not wrong, but step before this has issue
		}
		// this is ok: when building member, it directly uses ctor 
		Car(int cyl) : _engine(cyl) {}
};

