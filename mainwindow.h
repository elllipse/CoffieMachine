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
    void get_value(const QString& n, int a) {
        name = n;
        amount = a;
    }
    virtual QString show() const = 0;
    QString get_name() const { return name; }
    int get_amount() const { return amount; }
    virtual ~Ingredient() = default;
};

// Сухие ингредиенты
class Dry_ing : public Ingredient {
private:
    int grinding_time;
public:
    void get_dryvalue(const QString& ingredient, int time) {
        get_value(ingredient, 0);
        grinding_time = time;
    }
    QString show() const override {
        return QString("Сухой ингредиент: %1 (помол: %2 сек)").arg(name).arg(grinding_time);
    }
    int get_grinding() const {
        return grinding_time;
    }
};

// Мокрые ингредиенты
class Wet_ing : public Ingredient {
private:
    int heating_time;
public:
    void get_wetvalue(const QString& ingredient, int time) {
        get_value(ingredient, 0);
        heating_time = time;
    }
    QString show() const override {
        return QString("Мокрый ингредиент: %1 (нагрев: %2 сек)").arg(name).arg(heating_time);
    }
    int get_heating() const {
        return heating_time;
    }
};

// Структура рецепта
struct Recipe {
    QString name;
    std::vector<Dry_ing> dry_ingredients;
    std::vector<Wet_ing> wet_ingredients;
    QString description;

    Recipe() = default;
    Recipe(const QString& n, const QString& desc) : name(n), description(desc) {}
};

// Класс настроек напитка
class DrinkSettings {
private:
    QString strength; // "слабый", "средний", "крепкий"
    int temperature; // градусы
    int sugar_amount; // ложки сахара

public:
    DrinkSettings() : strength("средний"), temperature(75), sugar_amount(0) {}

    void set_strength(const QString& str) {
        strength = str;
    }

    void set_temperature(int temp) {
        temperature = temp;
    }

    void set_sugar(int sugar) {
        sugar_amount = sugar;
    }

    QString show_settings() const {
        return QString("Крепость: %1, Температура: %2°C, Сахар: %3 ложек").arg(strength).arg(temperature).arg(sugar_amount);
    }

    void apply_settings(Recipe& recipe) const {
        // Добавляем сахар если нужно
        if (sugar_amount > 0) {
            Dry_ing sugar;
            sugar.get_dryvalue("Сахар", 3 * sugar_amount); // 3 сек на ложку
            recipe.dry_ingredients.push_back(sugar);
        }

        // Настраиваем температуру (влияет на время нагрева)
        for (auto& ing : recipe.wet_ingredients) {
            int base_time = ing.get_heating();
            int temp_factor = (temperature - 75) / 5; // каждые 5 градусов +1 сек
            ing.get_wetvalue(ing.get_name(), base_time + temp_factor);
        }
    }

    QString get_strength() const { return strength; }
    int get_temperature() const { return temperature; }
    int get_sugar() const { return sugar_amount; }
};

// Основной класс кофемашины
class CoffeeMachine {
private:
    std::map<int, Recipe> recipes;
    int next_recipe_id; // для кастомных рецептов

public:
    CoffeeMachine() : next_recipe_id(100) {} // кастомные рецепты с ID от 100

    // Инициализация рецептов
    void initialize_recipes() {
        // Кофе с молоком
        Recipe coffee_with_milk("Кофе с молоком", "Нежный кофейный напиток с молоком");

        Dry_ing coffee_beans;
        coffee_beans.get_dryvalue("Кофейные зерна", 15);
        coffee_with_milk.dry_ingredients.push_back(coffee_beans);

        Wet_ing milk;
        milk.get_wetvalue("Молоко", 20);
        coffee_with_milk.wet_ingredients.push_back(milk);

        recipes[1] = coffee_with_milk;

        // Раф
        Recipe raff("Раф кофе", "Сладкий кофейный напиток со сливками и сиропом");

        Dry_ing raff_beans;
        raff_beans.get_dryvalue("Кофейные зерна", 12);
        raff.dry_ingredients.push_back(raff_beans);

        Wet_ing cream;
        cream.get_wetvalue("Сливки", 15);
        raff.wet_ingredients.push_back(cream);

        Wet_ing syrup;
        syrup.get_wetvalue("Ванильный сироп", 10);
        raff.wet_ingredients.push_back(syrup);

        recipes[2] = raff;

        // Эспрессо
        Recipe espresso("Эспрессо", "Классический крепкий кофе");

        Dry_ing esp_beans;
        esp_beans.get_dryvalue("Кофейные зерна", 20);
        espresso.dry_ingredients.push_back(esp_beans);

        Wet_ing water;
        water.get_wetvalue("Вода", 25);
        espresso.wet_ingredients.push_back(water);

        recipes[3] = espresso;
    }

    // Приготовление напитка
    QString prepare_recipe(int recipe_number, const DrinkSettings& settings, int& total_time) {
        auto it = recipes.find(recipe_number);
        if (it == recipes.end()) {
            return "Рецепт не найден!";
        }

        Recipe recipe = it->second;
        DrinkSettings temp_settings = settings;
        temp_settings.apply_settings(recipe);

        int dry_time = 0;
        int wet_time = 0;
        QString result;

        result += "=== Приготовление: " + recipe.name + " ===\n";
        result += "С настройками: " + settings.show_settings() + "\n";
        result += "Описание: " + recipe.description + "\n\n";
        result += "Ингредиенты:\n";

        // Обработка сухих ингредиентов
        for (const auto& dry : recipe.dry_ingredients) {
            result += dry.show() + "\n";
            dry_time += dry.get_grinding();
        }

        // Обработка мокрых ингредиентов
        for (const auto& wet : recipe.wet_ingredients) {
            result += wet.show() + "\n";
            wet_time += wet.get_heating();
        }

        total_time = dry_time + wet_time + 10; // +10 сек на смешивание

        result += "\nПроцесс приготовления...\n";
        result += "Измельчение: " + QString::number(dry_time) + " сек\n";
        result += "Нагрев: " + QString::number(wet_time) + " сек\n";
        result += "Смешивание: 10 сек\n";
        result += "Общее время приготовления: " + QString::number(total_time) + " сек\n";
        result += "Ваш " + recipe.name + " готов! Приятного аппетита!\n";

        return result;
    }

    // Получить стандартные рецепты
    QMap<int, QString> get_standard_recipes() const {
        QMap<int, QString> standard;
        for (int i = 1; i <= 3; i++) {
            auto it = recipes.find(i);
            if (it != recipes.end()) {
                standard[i] = it->second.name;
            }
        }
        return standard;
    }

    // Получить кастомные рецепты
    QMap<int, QString> get_custom_recipes() const {
        QMap<int, QString> custom;
        for (int i = 100; i < next_recipe_id; i++) {
            auto it = recipes.find(i);
            if (it != recipes.end()) {
                custom[i] = it->second.name + " (пользовательский)";
            }
        }
        return custom;
    }

    // Создание кастомного рецепта
    QString create_custom_recipe(const QString& name, const QString& description,
                                const QList<QPair<QString, int>>& dry_ingredients,
                                const QList<QPair<QString, int>>& wet_ingredients) {
        Recipe custom(name, description);

        // Добавление сухих ингредиентов
        for (const auto& ing : dry_ingredients) {
            Dry_ing dry;
            dry.get_dryvalue(ing.first, ing.second);
            custom.dry_ingredients.push_back(dry);
        }

        // Добавление мокрых ингредиентов
        for (const auto& ing : wet_ingredients) {
            Wet_ing wet;
            wet.get_wetvalue(ing.first, ing.second);
            custom.wet_ingredients.push_back(wet);
        }

        recipes[next_recipe_id] = custom;
        QString result = QString("Рецепт '%1' создан с ID: %2").arg(name).arg(next_recipe_id);
        next_recipe_id++;
        return result;
    }

    Recipe get_recipe(int id) const {
        auto it = recipes.find(id);
        if (it != recipes.end()) {
            return it->second;
        }
        return Recipe();
    }
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_standardRecipeSelected();
    void on_customRecipeSelected();
    void on_addIngredientClicked();
    void onCreateRecipeClicked();
    void onPrepareStandardDrinkClicked();
    void onPrepareCustomDrinkClicked();
    void on_settingsChanged();
    void updateProgress();

private:
    void setupUI();
    void showPreparationProgress(int totalTime);
    void refreshCustomRecipes();

    CoffeeMachine machine;
    DrinkSettings currentSettings;

    // UI элементы
    QTabWidget *tabWidget;

    // Вкладка стандартных напитков
    QListWidget *standardRecipesList;
    QTextEdit *recipeInfoText;
    QPushButton *prepareStandardBtn;

    // Вкладка кастомных напитков
    QListWidget *customRecipesList;
    QPushButton *prepareCustomBtn;

    // Вкладка создания рецепта
    QLineEdit *recipeNameEdit;
    QTextEdit *recipeDescEdit;
    QListWidget *dryIngredientsList;
    QListWidget *wetIngredientsList;
    QLineEdit *ingredientNameEdit;
    QSpinBox *ingredientTimeSpin;
    QComboBox *ingredientTypeCombo;
    QPushButton *addIngredientBtn;
    QPushButton *createRecipeBtn;

    // Вкладка настроек
    QComboBox *strengthCombo;
    QSpinBox *temperatureSpin;
    QSpinBox *sugarSpin;

    // Прогресс бар
    QProgressBar *progressBar;
    QTimer *progressTimer;
    int preparationTime;
    int currentProgress;
};

#endif // MAINWINDOW_H