#include <iostream>
#include <iomanip>
#include <functional>

#define _USE_MATH_DEFINES // Required on some systems, like MSVC
#include <math.h>         // Для константы M_PI


/// <summary>
/// Функция, вычисляющая значение параболы y = 2x^2 - 5x + 3
/// </summary>
/// <param name="x">Значение аргумента</param>
/// <returns>Значение параболы в точке</returns>
double Parabola(double x)
{
  return 2 * x * x - 5 * x + 3;
}

/// <summary>
/// Вычисление производной функции, для которой можно посчитать значение в произвольной точке
/// </summary>
/// <param name="f">Указатель на функцию, для которой нужно найти производную</param>
/// <param name="x">Точка, в которой необходимо вычислить значение производной</param>
/// <param name="dx">Приращение аргумента, которое будет использовано для вычисления производной</param>
/// <returns>Значение производной функции f в точке x</returns>
double Diff(double(*f)(double), double x, double dx)
{
  return (f(x) - f(x - dx)) / dx;
}

/// <summary>
/// Вычисление методом трапеций определенного интеграла функции, для которой можно посчитать значение в произвольной точке
/// </summary>
/// <param name="f">Указатель на функцию, которую необходимо проинтегрировать</param>
/// <param name="x1">Левая граница интегрирования</param>
/// <param name="x2">Правая граница интегрирования</param>
/// <param name="dx">Приращение аргумента, которое будет использовано для вычисления интеграла</param>
/// <returns>Значения интеграла функции f от x1 до x2</returns>
double Integr(std::function<double(double)> f, double x1, double x2, double dx)
{
  double sum = 0;
  double x = x1;

  while (x < x2)
  {
    sum += dx * (f(x) + f(x + dx)) / 2;
    x += dx;
  }

  return sum;
}


/// <summary>
/// Интегрирование функции, заданной набором значений в определенных точках
/// </summary>
class Integrator
{
public:
  /// <summary>
  /// Добавление следующего значения функции
  /// </summary>
  /// <param name="x">Значение аргумента</param>
  /// <param name="y">Значение функции в точке x</param>
  /// <returns>Текущее накопленное значение интеграла</returns>
  double Tick(double x, double y)
  {
    if (bFirstPoint)
    {
      prev_x = x;
      prev_y = y;
      bFirstPoint = false;
    }
    else
    {
      sum += (x - prev_x) * (y + prev_y) / 2;
      prev_x = x;
      prev_y = y;
    }
    return sum;
  }

  /// <summary>
  /// Получение текущего значения интеграла
  /// </summary>
  /// <returns></returns>
  double value() { return sum; }

  /// <summary>
  /// Добавление следующего значения функции
  /// </summary>
  /// <param name="x">Значение аргумента</param>
  /// <param name="y">Значение функции в точке x</param>
  /// <returns>Текущее накопленное значение интеграла</returns>
  double operator()(double x, double y)
  {
    return Tick(x, y);
  }

protected:
  //Текущаяя накопленная сумма
  double sum = 0;
  //Флаг первой точки
  bool bFirstPoint = true;
  //Значение x в предыдущей точке
  double prev_x = 0;
  //Значение y в предыдущей точке
  double prev_y = 0;
};

int main()
{
  std::setlocale(LC_ALL, "rus");

  std::cout << "Вычисление значения производной численным методом для разных значений приращения аргумента" << std::endl;
  std::cout << "dx\tf`" << std::endl;
  for (int i = 1; i <= 15; i++)
  {
    double dx = pow(10, -i);
    std::cout << std::scientific << std::setprecision(0)
              << dx << "\t"
              << std::fixed << std::setprecision(10)
              << Diff(Parabola, 1, dx) << std::endl;
  }
  std::cout << std::endl;


  std::cout << "Вычисление значения интеграла численным методом для разных значений приращения аргумента" << std::endl;
  std::cout << "dx\tIntegral" << std::endl;
  std::function<double(double)> f = (double(*)(double)) &std::sin;
  for (int i = 1; i <= 6; i++)
  {
    double dx = pow(10, -i);
    std::cout << std::scientific << std::setprecision(0)
              << dx << "\t"
              << std::fixed << std::setprecision(10)
              << Integr(f, 0, M_PI, dx) << std::endl;
  }
  std::cout << std::endl;


  std::cout << "Вычисление значения интеграла численным методом для функции, заданной набором значений" << std::endl;
  Integrator intgr;

  for (double x = M_PI; x < 3*M_PI; x += 0.01)
    intgr(x, sin(x));
  
  std::cout << std::fixed << std::setprecision(10)
            << intgr.value()
            << std::endl;


  return 0;
}