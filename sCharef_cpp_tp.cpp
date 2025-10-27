#include <iostream>
#include <algorithm>
#include <vector>  
#include <iterator>
#include <cmath>
#include <random>
#include <fstream>
#include <string>
using namespace std;

/*
    CHAREF Sohel    3A AVM  2023-2024

    TP C++          Février 2024


    But du TP
        Faire le programme de K-moyenne (TD4) sauf que:
            Les coordonnées sont les couleurs r,g,b
        
        Ensuite:
            on lira une image .ppm
            on appliquera notre algorithme de K-moyenne adapté en 3 coordonnées RGB
            on ecrit sur un fichier l'image qui en résulte


    Note importante (bug étrange que j'ai eu):
        Si le programme est compilé et executé sur Windows
            Pour des raisons que j'ignore, lors de la toute première execution (juste aprés compilation), le programme met quelques secondes avant de démarer (demander la valeur de k)
            Tandis que si on execute une nouvelle fois le même fichier (donc sans compiler à nouveau), là il demarre immédiatement.
        
        Parcontre, je n'ai pas eu ce problème sur Ubuntu.

        Je le met en note au cas où ce soucis ce produit à nouveau car pour le coup je ne sais pas si cela vient du programme ou de l'OS.
        Personnellement, comme dit plus haut, j'ai eu ce problème de première exécution post-compilation sur Windows mais pas sur Ubuntu, donc je suppose que c'est potentiellement l'OS
*/


class Couleur{
    //La classe couleur stockera la couleur r,g,b de chaque pixels de l'image
    double r,g,b;
    public:
        Couleur();    //Nous allons generer du noir par default
        Couleur(const Couleur&);
        Couleur& operator=(const Couleur&);
        ~Couleur() = default;
        Couleur(double, double, double);

        double get_r() const;
        double get_g() const;
        double get_b() const;

        void set_r(double);
        void set_g(double);
        void set_b(double);

        Couleur operator+(const Couleur&);
        Couleur& operator+=(Couleur&);
        bool operator!=(const Couleur&);
};

Couleur::Couleur(): r(0), g(0), b(0) {}
Couleur::Couleur(const Couleur& color): r(color.r), g(color.g), b(color.b) {} 
Couleur::Couleur(double n_r, double n_g, double n_b): r(n_r), g(n_g), b(n_b) {}
Couleur& Couleur::operator=(const Couleur& color){
    r = color.r;
    g = color.g;
    b = color.b;
    return *this;
}
double Couleur::get_r() const{return r;}
double Couleur::get_g() const{return g;}
double Couleur::get_b() const{return b;}

void Couleur::set_r(double rr){r = rr;}
void Couleur::set_g(double gg){g = gg;}
void Couleur::set_b(double bb){b = bb;}

Couleur Couleur::operator+(const Couleur& color){
    Couleur resultat(r + color.r, g + color.g, b + color.b);
    return resultat;
}

Couleur& Couleur::operator+=(Couleur& color){
    *this = *this + color;
    return *this;
}

bool Couleur::operator!=(const Couleur& color){
    if(color.r == r && color.g == g && color.b == b) return false;
    else return true; 
}

class Image{
    vector<Couleur> pixels;
    //Les pixels seront stocker dans un vecteur, ils seront lu de haut en bas et de gauche a droite
    int largeur, longeur, colorDepth;

    public:
        Image();
        Image(const Image&);
        Image& operator=(const Image& );
        ~Image() = default;
        Image(int, int, int ,vector<Couleur>);

        vector<Couleur>& get_all_pixels();
        int get_longeur();
        int get_largeur();
        int get_colorDepth();

        void read_image(string );
        void write_image(string );
        Couleur get_pixel(int x, int y);

};

Image::Image(): pixels(), largeur(0), longeur(0), colorDepth(0) {}

Image::Image(const Image& im): pixels(im.pixels), largeur(im.largeur), longeur(im.longeur), colorDepth(im.colorDepth) {}

Image& Image::operator=(const Image& im){
    largeur = im.largeur;
    longeur = im.longeur;
    colorDepth = im.colorDepth;
    pixels = im.pixels;
    return *this;
}

Image::Image(int longue, int large, int depth, vector<Couleur> colors):
    pixels(colors), largeur(large), longeur(longue),  colorDepth(depth)  {}

void Image::read_image(string nom_image){
    // Ici sera la fonction de lecture d'une image
    ifstream myfile((nom_image+".ppm").c_str());
    char c;
    double tempR,tempG,tempB;
    bool is_commentary = false;
    if(myfile.fail()) throw runtime_error("Opening Fail");
    else{
        myfile.get(c);
        if(c!='P') throw runtime_error("Bad Type");
        myfile.get(c);
        if(c!='3') throw runtime_error("Bad Type");
        myfile.get(c);
        if(c!='\n') throw runtime_error("Bad Type");
        myfile.get(c);
        if(c == '#') is_commentary = true;
        while(is_commentary){
            myfile.get(c);
            if(c == '\n') is_commentary = false;
        }
        myfile >> longeur;
        myfile >> largeur;
        myfile >> colorDepth;
        while(!myfile.eof()){
            myfile >> tempR >> tempG >> tempB;
            Couleur tempPixel(tempR,tempG,tempB);
            pixels.push_back(tempPixel);
        }
        
    }
    myfile.close();
    cout << "Fichier correctement importer" << endl;
}

void Image::write_image(string nom_fichier){
    //Ecriture de l'image modifier
    ofstream myfile((nom_fichier+".ppm").c_str());
    int cr;
    if(myfile.fail()) throw runtime_error("Opening Fail");
    else{
            myfile << "P3\n#tp_cpp_kmoyenne\n" << longeur <<" "<< largeur <<'\n' << colorDepth << '\n';
            cr = longeur;
            for(int i=0; i<longeur*largeur; i++){
                myfile << (int)pixels[i].get_r() <<" "<< (int)pixels[i].get_g() <<" "<< (int)pixels[i].get_b() <<" ";
                if(--cr) myfile << " ";
                else{
                    myfile <<'\n';
                    cr = longeur;
                }
            }
    }
    myfile << '\n';
    myfile.close();
    cout << "Fichier correctement exporter" << endl;
}

Couleur Image::get_pixel(int x, int y){return pixels[y*longeur+x];}

int Image::get_largeur() {return largeur;}
int Image::get_longeur() {return longeur;}
int Image::get_colorDepth() {return colorDepth;}
vector<Couleur>& Image::get_all_pixels() {return pixels;}

vector<Couleur> random_point_generator(Image& image , int nbrPoints){
    //generation de k (nbrPoints) points de manière pseudo aléatoire
    random_device rd;
    mt19937 gen(rd());
    int xx = image.get_longeur() - 1, yy = image.get_largeur() - 1;
    uniform_real_distribution<> disX(0,xx);
    uniform_real_distribution<> disY(0,yy);
    vector<Couleur> vec;
    Couleur temp;
    for(int k = 0; k < nbrPoints; k++){
        temp = image.get_pixel(disX(gen), disY(gen));
        vec.push_back(temp);
    }
    return vec;
}

double distance_entre2_points(const Couleur a, const Couleur b){
    //Calcule de distance entre 2 points
    auto dr = b.get_r() - a.get_r(), dg= b.get_g() - a.get_g(), db = b.get_b() - a.get_b();
    return sqrt(dr*dr+dg*dg+db*db); 
}


void new_k_position(vector<Couleur>& points, vector<Couleur>& k_moy){
    //Algorithme de la nouvelle position des k pour l'algorithme des k-moyenne
    //Nous donnons l'adresse des vecteurs afin d'éviter de les copier totalement (gagner en performance)
    int k_plus_proche, nbr_k = k_moy.size();
    double plus_petite_distance, temp;
    Couleur color_temp;
    vector<Couleur> somme_des_points_proches = k_moy, new_k_position;
    vector<int> nbrPoints;
    //mise en place tableau de stockage du nombre de pixels relier à chaque k
    for(auto i = 0; i < nbr_k; i++){
        nbrPoints.push_back(1);
    }
    //Calcul des clusters
    for(auto i = points.begin(); i!= points.end();i++){
        plus_petite_distance = -4;
        color_temp = *i;
        for(int j = 0; j < nbr_k; j++){
            temp = distance_entre2_points(k_moy.at(j),color_temp);
            if(temp < plus_petite_distance || plus_petite_distance == -4){
                k_plus_proche = j;
                plus_petite_distance = temp;
            }
        }
        somme_des_points_proches[k_plus_proche] += color_temp;
        nbrPoints[k_plus_proche]+= 1;
    }
    //affectations des nouvelles positions
    for(int j = 0; j < nbr_k; j++){
        color_temp = {somme_des_points_proches[j].get_r() / nbrPoints[j], somme_des_points_proches[j].get_g() / nbrPoints[j], somme_des_points_proches[j].get_b() / nbrPoints[j]};
        k_moy[j] = color_temp;
    }
}

Image set_color_for_points(Image& image, vector<Couleur>& moy){
    //Applique les couleurs de chaque pixel à son cluster
    vector<Couleur> colorOfPoints;
    int smaller_distance_k_point, k_count = moy.size(), image_count = image.get_all_pixels().size();
    double small_distance, temp;
    vector<int> nbrPoints;
    Couleur pointColor;
    for(int i = 0; i < k_count ; i++){
        nbrPoints.push_back(1);
    }
    for(int i = 0; i!= image_count; ++i){
        small_distance = -4;
        for(int j = 0; j < k_count; j++){
            temp = distance_entre2_points(moy[j],image.get_all_pixels()[i]);
            if(temp < small_distance || small_distance == -4){
                smaller_distance_k_point = j;
                small_distance = temp;
            }
        }
        colorOfPoints.push_back(moy[smaller_distance_k_point]);
    }
    cout << "image colorier" << endl;
    return Image(image.get_longeur(), image.get_largeur(), image.get_colorDepth(), colorOfPoints);
}

int main(){
    int k, i;
    cout << "Donnez le nombre (entier positif) de couleurs qu'aura l'image final:" << endl;
    cin >> k;
    cout << endl;
    //Lecture image (on suppose que c'est d'office en ppm)
    Image mon_image;
    try{
        //Pas besoins de mettre le .ppm, le programme prend directement en charge l'ajout du .ppm
        mon_image.read_image("plage");
    }
    catch(exception& e){
        cout << "Erreur: " << e.what() << endl;
        return 1;
    }

    //Choix des couleurs dans l'image
    vector<Couleur> liste_pixel_k = random_point_generator(mon_image,k);

    //Variation des k points
    vector<Couleur> previous_iteration;
    bool is_reaffecter = false;
    while(!is_reaffecter){
        previous_iteration = liste_pixel_k;
        new_k_position(mon_image.get_all_pixels(), liste_pixel_k);
        is_reaffecter = true;
        i = 0;
        while(i < k && is_reaffecter){
            if(liste_pixel_k[i] != previous_iteration[i]) is_reaffecter = false;
            else i++;
        }
    }

    //Coloriage des pixels qui appartient aux clusters
    mon_image = set_color_for_points(mon_image, liste_pixel_k);

    //Exporte l'image en fichier .ppm (idem pas besoins de présiser le .ppm)
    mon_image.write_image("dessin_modif");
    return 0;
}