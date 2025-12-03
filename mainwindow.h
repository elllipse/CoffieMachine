#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QPushButton>
#include <QLabel>
#include <QListWidget>
#include <QTextEdit>
#include <QSpinBox>
#include <QComboBox>
#include <QLineEdit>
#include <QGroupBox>
#include <QMessageBox>
#include <QTabWidget>
#include <QProgressBar>
#include <QTimer>
#include <QMap>
#include <vector>
#include <map>

// Базовый класс ингредиента
class Ingredient {
protected:
    QString name;
    int amount;

public:
    void set_value(const QString& name_value, int amount_value) {
        name = name_value;
        amount = amount_value;
    }

    virtual QString show() const = 0;
    QString get_name() const { return name; }
    int get_amount() const { return amount; }
    virtual ~Ingredient() = default;
};

// Сухие ингредиенты
class DryIngredient : public Ingredient {
private:
    int grinding_time;

public:
    void set_dry_value(const QString& ingredient_name, int grinding_time_value) {
        set_value(ingredient_name, 0);
        grinding_time = grinding_time_value;
    }

    QString show() const override {
        return QString("Сухой ингредиент: %1 (помол: %2 сек)").arg(name).arg(grinding_time);
    }

    int get_grinding_time() const {
        return grinding_time;
    }
};

// Мокрые ингредиенты
class WetIngredient : public Ingredient {
private:
    int heating_time;

public:
    void set_wet_value(const QString& ingredient_name, int heating_time_value) {
        set_value(ingredient_name, 0);
        heating_time = heating_time_value;
    }

    QString show() const override {
        return QString("Мокрый ингредиент: %1 (нагрев: %2 сек)").arg(name).arg(heating_time);
    }

    int get_heating_time() const {
        return heating_time;
    }
};

// Структура рецепта
struct Recipe {
    QString name;
    std::vector<DryIngredient> dry_ingredients;
    std::vector<WetIngredient> wet_ingredients;
    QString description;

    Recipe() = default;
    Recipe(const QString& recipe_name, const QString& recipe_description)
        : name(recipe_name), description(recipe_description) {}
};

// Класс настроек напитка
class DrinkSettings {
private:
    QString strength; // "слабый", "средний", "крепкий"
    int temperature; // градусы
    int sugar_amount; // ложки сахара

public:
    DrinkSettings() : strength("средний"), temperature(75), sugar_amount(0) {}

    void set_strength(const QString& strength_value) {
        strength = strength_value;
    }

    void set_temperature(int temperature_value) {
        temperature = temperature_value;
    }

    void set_sugar(int sugar_value) {
        sugar_amount = sugar_value;
    }

    QString show_settings() const;
    void apply_settings(Recipe& recipe) const;

    QString get_strength() const { return strength; }
    int get_temperature() const { return temperature; }
    int get_sugar_amount() const { return sugar_amount; }
};

// Основной класс кофемашины
class CoffeeMachine {
private:
    std::map<int, Recipe> recipes;
    int next_recipe_id; // для кастомных рецептов

public:
    CoffeeMachine() : next_recipe_id(100) {} // кастомные рецепты с ID от 100

    void initialize_recipes();
    QString prepare_recipe(int recipe_number, const DrinkSettings& settings, int& total_time);
    QMap<int, QString> get_standard_recipes() const;
    QMap<int, QString> get_custom_recipes() const;
    QString create_custom_recipe(const QString& name, const QString& description,
                                const QList<QPair<QString, int>>& dry_ingredients,
                                const QList<QPair<QString, int>>& wet_ingredients);
    Recipe get_recipe(int id) const;

private:
    void add_standard_coffee_with_milk();
    void add_standard_raff();
    void add_standard_espresso();
    QString build_preparation_result(const Recipe& recipe, const DrinkSettings& settings,
                                     int dry_time, int wet_time, int total_time) const;
    int calculate_total_preparation_time(int dry_time, int wet_time) const;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_standard_recipe_selected();
    void on_custom_recipe_selected();
    void on_add_ingredient_clicked();
    void on_create_recipe_clicked();
    void on_prepare_standard_drink_clicked();
    void on_prepare_custom_drink_clicked();
    void on_settings_changed();
    void update_progress();

private:
    void setup_ui();
    void setup_standard_tab();
    void setup_custom_tab();
    void setup_create_tab();
    void setup_settings_tab();
    void connect_signals();
    void show_preparation_progress(int total_time);
    void refresh_custom_recipes();
    QString build_recipe_info_text(const Recipe& recipe) const;

    CoffeeMachine machine;
    DrinkSettings current_settings;

    // UI элементы
    QTabWidget *tab_widget;

    // Вкладка стандартных напитков
    QListWidget *standard_recipes_list;
    QTextEdit *recipe_info_text;
    QPushButton *prepare_standard_btn;

    // Вкладка кастомных напитков
    QListWidget *custom_recipes_list;
    QPushButton *prepare_custom_btn;

    // Вкладка создания рецепта
    QLineEdit *recipe_name_edit;
    QTextEdit *recipe_desc_edit;
    QListWidget *dry_ingredients_list;
    QListWidget *wet_ingredients_list;
    QLineEdit *ingredient_name_edit;
    QSpinBox *ingredient_time_spin;
    QComboBox *ingredient_type_combo;
    QPushButton *add_ingredient_btn;
    QPushButton *create_recipe_btn;

    // Вкладка настроек
    QComboBox *strength_combo;
    QSpinBox *temperature_spin;
    QSpinBox *sugar_spin;

    // Прогресс бар
    QProgressBar *progress_bar;
    QTimer *progress_timer;
    int preparation_time;
    int current_progress;
};

#endif // MAINWINDOW_H