# Report "Python bindings"

### Author: Oleksandr Kuprii
### Date: 25-12-2022
### Email: [510190@student.saxion.nl](mailto:510190@student.saxion.nl)

---


## Table contents
1. Introduction
2. Use cases
3. Challenges
   1. Marshalling data types
   2. Mutable/immutable types
   3. Managing memory
4. Tools
5. My project
6. Methodology
7. Project structure
8. Build systems
9. Library source code
   1. Class declaration
   2. Class implementation
   3. Binding
      1. First steps
      2. Defining a module
      3. Defining a class
      4. Defining functions
      5. Defining constructors
      6. Defining a constructor with **kwargs
      7. Defining normal methods
      8. Operator overloading
      9. Function overloading
10. Conclusion



## 1. Introduction
To begin with, Python bindings are used to extend Python with C/C++ code. Creating Python bindings is useful when you 
already have a large, tested, stable library written in C++ (Jim Anderson, 2022). You may take advantage of easy Python 
syntax to communicate to this library. Moreover, you may want to speed up a particular section of your Python 
code by converting a critical section to C (Jim Anderson, 2022).


## 2. Use cases
Plenty of Python libraries require fast execution for high-load computations. Apparently, Python cannot provide this 
functionality, so developers write libraries in C/C++ and then bind them to Python. For instance, Much of NumPy is 
written in C (numpy.org, 2022). The core and most critical parts are written in C to run more efficiently. But 
Python `numpy` library lets programmers utilise all functions with ease.
Similarly, PyTorch is partially written in C++ (nvidia.com, 2022).


## 3. Challenges
Generally, running code from a different language is not easy. There are three main challenges:
* Marshalling data types
* Mutable/immutable types
* Managing memory

### 3.1 Marshalling data types
Marshalling data types is the process of transforming the memory representation of an object into a data format 
suitable for storage or transmission (Wikipedia, 2022). In our case, Python bindings use marshalling to prepare data 
to move it from Python to C or vice versa (Jim Anderson, 2022). Python bindings need to do marshalling because Python 
and C store data in different ways. (Jim Anderson, 2022).

### 3.2 Mutable/immutable types
Python objects can be mutable or immutable (docs.python.org, 2022). However, all parameters in C are passed by value.
You need to consider immutability in Python when developing bindings.

### 3.3 Managing memory
A C developer must ensure to free all allocated resources once and only once. Python has an automatic garbage 
collector (docs.python.org, 2022). While both approaches have its advantages, the programmer should know where the 
object is created and ensure that it is deallocated once.


## 4. Tools
There are many approaches to bind C/C++ code to Python. The most popular are:
1. ctypes
2. CFFI
3. PyBind11
4. Cython

After comparing all of them, I decided to choose PyBind11. It supports C++, has detailed documentation with examples and
holds big community.


## 5. My project
I set up a task to create a C++ class for Counter and create a library from it. Counter class is implemented in 
collections module in Python standard library. Counter is a class for counting objects. It inherits from dictionary, 
but also provides additional methods (docs.python.org).
You can familiarise with Counter class [in the Python documentation](https://docs.python.org/3/library/collections.html?highlight=counter#collections.Counter).


## 6. Methodology
I took an iterative development approach which consisted of these steps.
1. Write C++ code
2. Write bindings
3. Build the library
4. Write Python program that uses the library
5. Test everything


## 7. Project structure
The project has the following structure:
```text
project
│   .gitignore
│   CMakeLists.txt
│   main.py   
│   requirements.txt
│   setup.py
│   
└───pybind11
│   │   ...
│   
└───src
│   │   bind.cpp
│   │   counter.cpp
│   │   counter.h
│
│───venv
    │   ...
```

`.gitignore` - specify untracked files that Git should ignore  
`CMakeLists.txt` - a set of instructions describing project for CMake tool  
`main.py` - main entry for Python to test the library  
`requirements.txt` - a file listing all the dependencies for a Python project  
`setup.py` - a Python script typically included with Python-written libraries or apps

`pybind/` - pybind11 repository (required when using CMake)

`src/` - a directory with source files for the library  
`src/bind.cpp` - a file describing how to bind C++ code to Python  
`src/counter.cpp` - implementation of the class  
`src/counter.h` - declaration of the class  

`venv/` - Python virtual environment


## 8. Build systems
There are several ways to build the project.

1. Manual build - running a single command to create a library file.  

   Link bind.cpp and counter.cpp to .so file. The library can be imported with name counter.
   ```shell
   c++ -O3 -Wall -shared -std=c++14 -fPIC $(python3 -m pybind11 --includes) bind.cpp counter.cpp -o counter$(python3-config --extension-suffix)
   ```
   
   However, this command did not work on Mac M1. So I added this flag `-undefined dynamic_lookup`.
   The command I used:
   ```shell
   c++ -O3 -Wall -shared -std=c++14 -fPIC $(python3 -m pybind11 --includes) bind.cpp counter.cpp -o counter$(python3-config --extension-suffix) -undefined dynamic_lookup
   ```

2. CMake - create one config file and build with CMake. You need to download the pybind11 repository and place it in the
   root of the project (see chapter 7. Project structure). You can download it from [pybind11 GitHub repository](https://github.com/pybind/pybind11)
   or using [this link](https://github.com/pybind/pybind11/archive/refs/heads/master.zip) directly.
3. Setuptools - lets you create PyPi library.
   ```shell
   python3 setup.py install
   ```

**_Important:_** it works only with Python 3.10 for me. Maybe it is because of my Mac M1. Had you encountered to any
problems, try changing the version of Python.

I mostly used CMake as it is natively supported by CLion. Besides, my recommendation is to use CMake as it lets you
build the library in a predefined way by executing only one command. What's more, you will get highlighted syntax in 
CLion which makes the development process easier.  
However, if you want to create a Python package, you should consider using setuptools.



## 9. Library source code
The source code of the library is located in `src/` directory. It consists of declaration and implementation files. 
In addition, there is a `bind.cpp` file to bind C++ code to the Python library. 

### 9.1. Class declaration
Counter class is declared in `counter.h` file. The class contains four constructors, various public methods and 
overloads [] operator. The list of available methods and their detailed description can be found in the comments inside
of `counter.h` file.

### 9.2. Class implementation
Counter class is implemented in C++ in `counter.cpp` file.

### 9.3. Binding
After the class was implemented, it should be bound to Python. `bind.cpp` file takes care of it. We should describe how 
C++ code is called from Python.

#### 9.3.1. First steps
Firstly, we include headers of our library and pybind11:

```c++
#include "counter.h"
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
```

Then, we introduce shorter name for `pybind11` interface:

```c++
namespace py = pybind11;
```

#### 9.3.2. Defining a module
The PYBIND11_MODULE() macro creates a function that will be called when an import statement is issued from Python. 
The module name (counter) is given as the first macro argument (it should not be in quotes). The second argument
(m) defines a variable of type py::module_ which is the main interface for creating binding (pybind11.readthedocs.io, 2022).

```c++
// Create a Python module "counter"
PYBIND11_MODULE(counter, m) {
    ...
}
```

#### 9.3.3. Defining a class
Pybind11 lets you define a class with name **Counter** using this command:

```c++
// Create a Python class Counter
py::class_<Counter>(m, "Counter")
```

#### 9.3.4. Defining functions
The method module_::def() generates binding code that exposes the function to Python (pybind11.readthedocs.io, 2022). 
You can both define constructors and simple methods. 

#### 9.3.5 Defining constructors
This line of code binds a constructor which takes a string argument.

```c++
// A constructor with string argument
.def(py::init<const std::string&>())
```

Similarly, constructors that take a vector of strings or a dictionary are bound.

#### 9.3.6. Defining a constructor with **kwargs
Python **\*args** and **\*\*kwargs** allow you to pass multiple arguments or keyword arguments to a function (Davide Mastromatteo, 2022).
We want our constructor to support these key-value arguments to give more flexibility to the developers. Although there
is no analogy in C++, we need to find a way around it. We can detect if kwargs are passed to the function. And if it is 
the case, we cast them to the C++ map and call the constructor which takes a map object.

```c++
// Default constructor. It accepts key-value arguments. If they exist,
// they are cast to a map and passed to another constructor
.def(py::init(
   [] (const py::kwargs& kwargs) {
       return Counter(kwargs.cast<std::map<std::string, int>>());
   }
))
```

#### 9.3.7. Defining normal methods
Now, let's bind normal methods of the class: `total()`, `elements()` and `clear()`. We will use the same `.def()`
function as for the constructors but with different arguments. The first one is the name of the Python method to bind,
the second one - C++ function pointer.

```c++
// Bind normal methods
.def("total", &Counter::total)
.def("elements", &Counter::elements)
.def("clear", &Counter::clear)
```

#### 9.3.8. Operator overloading
It is possible to overload operators (in Python they are called magic methods).

```c++
// Bind Python magic methods
// __getitem__ - a magic method that allows its instances to use
// the [] (indexer) operators
.def("__getitem__", &Counter::operator[])

// __setitem__ - a magic method used for assigning a value to an item
.def("__setitem__", &Counter::set)

// __repr__ - a magic method to represent a class's objects as a string
.def("__repr__", &Counter::print)
```

#### 9.3.9. Function overloading
Pybind11 provides functionality to bind overloaded functions. It is achieved by casting the function pointer according
to the function parameters' types.

This code snippet shows the binding of `most_common` function with no parameters and with one integer parameter.

```c++
// Bind overloaded method
.def("most_common", py::overload_cast<>(&Counter::most_common))
.def("most_common", py::overload_cast<int>(&Counter::most_common));
```


## 10. Conclusion
In this project I tried to bind C++ to Python library. For this purpose I implemented Counter class in C++. It works
similarly to Counter class from Python's collections package. After implementing the library in C++ I used Pybind11.
This report describes several build systems, however I mostly used CMake.


## Bibliography
1. https://realpython.com/python-bindings-overview/
2. https://numpy.org/doc/stable/user/building.html
3. https://www.nvidia.com/en-us/glossary/data-science/pytorch/
4. https://docs.python.org/
5. https://pybind11.readthedocs.io/
6. https://realpython.com/python-kwargs-and-args/
