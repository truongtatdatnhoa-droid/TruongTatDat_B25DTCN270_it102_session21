#include <stdio.h>
#include <string.h>

struct Car{
	
	char nameCar[50];
	int yearCar;
	float giaCar;
	
};


int main(){
	
	struct Car myCar;
	
	strcpy(myCar.nameCar, "honda"); 
	myCar.yearCar = 2022;
	myCar.giaCar = 100.051;
	
	printf("tên xe là : %s \n", myCar.nameCar );
	printf("năm sản xuất : %d \n", myCar.yearCar);
	printf("giá xe : %f\n", myCar.giaCar);
	
	
	return 0;
}