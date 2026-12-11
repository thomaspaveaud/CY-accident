all : exec

year_data.o : Year_Data.c Year_Data.h
	gcc -o year_data.o -c Year_Data.c

age_data.o : age_data.c age_data.h
	gcc -o age_data.o -c age_data.c
	
crash_data.o : crash_data.c crash_data.h
	gcc -o crash_data.o -c crash_data.c
	
main.o :main.c crash_data.c age_data.c Year_Data.c
	gcc -o main.o -c main.c
		
exec : main.o crash_data.o age_data.o year_data.o
	gcc *.o -o exec 

clean :
	rm exec
	rm *.o
