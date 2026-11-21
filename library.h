typedef struct n{
    int id;
    struct n **links;
} Node;


int get_number_nodes(int argc ,char *argv[]);
int get_links_nodes(int argc ,char *argv[]);
int get_start_nodes(int argc ,char *argv[]);
int get_end_nodes(int argc ,char *argv[]);
