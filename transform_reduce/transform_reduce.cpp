// transform_reduce.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

// https://medium.com/@simontoth/daily-bit-e-of-c-std-transform-reduce-ae7a3772e848
// https://en.cppreference.com/w/cpp/algorithm/transform_reduce
// https://en.cppreference.com/w/cpp/algorithm/transform_reduce#Example
//    
#include <iostream>
#include <vector>
#include <numeric>
#include <execution>

std::vector<double> values {2.3, 9.1, 4.7, 7.1, 1.9, 5.2};
std::vector<double> predictions{ 1.0, 2.0, 3.0, 4.0, 5.0, 6.0 };

// Calculate the mean squared error:
auto mse = std::transform_reduce(values.begin(), values.end(),  // all elements
	                             predictions.begin(),           // first elemnt from second range
								 0.0,                           // initial value, also indicates the type of accumulator
								 std::plus<double>{},           // binary operation to combine results
								 [](double val, double pred) {
									return (val - pred) * (val - pred);
								 })
	/ values.size(); // calculate the mean

// Same calculation using parallel execution policy
auto mse_par = std::transform_reduce(std::execution::par_unseq,		// parallel execution policy
									 values.begin(), values.end(),  // all elements
									 predictions.begin(),           // first elemnt from second range
									 0.0,                           // initial value, also indicates the type of accumulator
									 std::plus<double>{},           // binary operation to combine results
									 [](double val, double pred) {
										return (val - pred) * (val - pred);
									 })
	/ values.size(); // calculate the mean

// Unary (single-range) version is also supported:
std::vector<int> data{ 1,2,3,4,5 };
int sum_of_squares = std::transform_reduce(data.begin(), data.end(),  // all elements
										   0,                         // initial value, also indicates the type of accumulator
										   std::plus<int>{},          // binary operation to combine results
								          [](int v) { return v * v; }); // unary operation to transform elements

int main()
{
    std::cout << "mse: " << mse << "\n";
	std::cout << "mse_par: " << mse_par << "\n";
	std::cout << "sum_of_squares: " << sum_of_squares << "\n";

	std::cin.get(); // Wait for user input before closing the console window
	return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
