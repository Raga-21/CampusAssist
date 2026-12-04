#include "library.h"

int main(void)
{
    library_load_data();
    library_menu();
    library_free_all();

    return 0;
}