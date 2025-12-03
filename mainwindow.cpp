#include "mainwindow.h"

// ==================== DrinkSettings методы ====================
QString DrinkSettings::show_settings() const {
    return QString("Крепость: %1, Температура: %2°C, Сахар: %3 ложек")
           .arg(strength).arg(temperature).arg(sugar_amount);
}

void DrinkSettings::apply_settings(Recipe& recipe) const {
    // Добавляем сахар если нужно
    if (sugar_amount > 0) {
        DryIngredient sugar;
        sugar.set_dry_value("Сахар", 3 * sugar_amount); // 3 сек на ложку
        recipe.dry_ingredients.push_back(sugar);
    }

    // Настраиваем температуру (влияет на время нагрева)
    for (auto& ing : recipe.wet_ingredients) {
        int base_time = ing.get_heating_time();
        int temp_factor = (temperature - 75) / 5; // каждые 5 градусов +1 сек
        ing.set_wet_value(ing.get_name(), base_time + temp_factor);
    }
}

// ==================== CoffeeMachine методы ====================
void CoffeeMachine::initialize_recipes() {
    add_standard_coffee_with_milk();
    add_standard_raff();
    add_standard_espresso();
}

void CoffeeMachine::add_standard_coffee_with_milk() {
    Recipe coffee_with_milk("Кофе с молоком", "Нежный кофейный напиток с молоком");

    DryIngredient coffee_beans;
    coffee_beans.set_dry_value("Кофейные зерна", 15);
    coffee_with_milk.dry_ingredients.push_back(coffee_beans);

    WetIngredient milk;
    milk.set_wet_value("Молоко", 20);
    coffee_with_milk.wet_ingredients.push_back(milk);

    recipes[1] = coffee_with_milk;
}

void CoffeeMachine::add_standard_raff() {
    Recipe raff("Раф кофе", "Сладкий кофейный напиток со сливками и сиропом");

    DryIngredient raff_beans;
    raff_beans.set_dry_value("Кофейные зерна", 12);
    raff.dry_ingredients.push_back(raff_beans);

    WetIngredient cream;
    cream.set_wet_value("Сливки", 15);
    raff.wet_ingredients.push_back(cream);

    WetIngredient syrup;
    syrup.set_wet_value("Ванильный сироп", 10);
    raff.wet_ingredients.push_back(syrup);

    recipes[2] = raff;
}

void CoffeeMachine::add_standard_espresso() {
    Recipe espresso("Эспрессо", "Классический крепкий кофе");

    DryIngredient esp_beans;
    esp_beans.set_dry_value("Кофейные зерна", 20);
    espresso.dry_ingredients.push_back(esp_beans);

    WetIngredient water;
    water.set_wet_value("Вода", 25);
    espresso.wet_ingredients.push_back(water);

    recipes[3] = espresso;
}

QString CoffeeMachine::prepare_recipe(int recipe_number, const DrinkSettings& settings, int& total_time) {
    auto it = recipes.find(recipe_number);
    if (it == recipes.end()) {
        return "Рецепт не найден!";
    }

    Recipe recipe = it->second;
    DrinkSettings temp_settings = settings;
    temp_settings.apply_settings(recipe);

    int dry_time = 0;
    int wet_time = 0;

    // Обработка сухих ингредиентов
    for (const auto& dry : recipe.dry_ingredients) {
        dry_time += dry.get_grinding_time();
    }

    // Обработка мокрых ингредиентов
    for (const auto& wet : recipe.wet_ingredients) {
        wet_time += wet.get_heating_time();
    }

    total_time = calculate_total_preparation_time(dry_time, wet_time);
    return build_preparation_result(recipe, settings, dry_time, wet_time, total_time);
}

int CoffeeMachine::calculate_total_preparation_time(int dry_time, int wet_time) const {
    return dry_time + wet_time + 10; // +10 сек на смешивание
}

QString CoffeeMachine::build_preparation_result(const Recipe& recipe, const DrinkSettings& settings,
                                               int dry_time, int wet_time, int total_time) const {
    QString result;

    result += "=== Приготовление: " + recipe.name + " ===\n";
    result += "С настройками: " + settings.show_settings() + "\n";
    result += "Описание: " + recipe.description + "\n\n";
    result += "Ингредиенты:\n";

    // Сухие ингредиенты
    for (const auto& dry : recipe.dry_ingredients) {
        result += dry.show() + "\n";
    }

    // Мокрые ингредиенты
    for (const auto& wet : recipe.wet_ingredients) {
        result += wet.show() + "\n";
    }

    result += "\nПроцесс приготовления...\n";
    result += "Измельчение: " + QString::number(dry_time) + " сек\n";
    result += "Нагрев: " + QString::number(wet_time) + " сек\n";
    result += "Смешивание: 10 сек\n";
    result += "Общее время приготовления: " + QString::number(total_time) + " сек\n";
    result += "Ваш " + recipe.name + " готов! Приятного аппетита!\n";

    return result;
}

QMap<int, QString> CoffeeMachine::get_standard_recipes() const {
    QMap<int, QString> standard;
    for (int i = 1; i <= 3; i++) {
        auto it = recipes.find(i);
        if (it != recipes.end()) {
            standard[i] = it->second.name;
        }
    }
    return standard;
}

QMap<int, QString> CoffeeMachine::get_custom_recipes() const {
    QMap<int, QString> custom;
    for (int i = 100; i < next_recipe_id; i++) {
        auto it = recipes.find(i);
        if (it != recipes.end()) {
            custom[i] = it->second.name + " (пользовательский)";
        }
    }
    return custom;
}

QString CoffeeMachine::create_custom_recipe(const QString& name, const QString& description,
                                          const QList<QPair<QString, int>>& dry_ingredients,
                                          const QList<QPair<QString, int>>& wet_ingredients) {
    Recipe custom(name, description);

    // Добавление сухих ингредиентов
    for (const auto& ing : dry_ingredients) {
        DryIngredient dry;
        dry.set_dry_value(ing.first, ing.second);
        custom.dry_ingredients.push_back(dry);
    }

    // Добавление мокрых ингредиентов
    for (const auto& ing : wet_ingredients) {
        WetIngredient wet;
        wet.set_wet_value(ing.first, ing.second);
        custom.wet_ingredients.push_back(wet);
    }

    recipes[next_recipe_id] = custom;
    QString result = QString("Рецепт '%1' создан с ID: %2").arg(name).arg(next_recipe_id);
    next_recipe_id++;
    return result;
}

Recipe CoffeeMachine::get_recipe(int id) const {
    auto it = recipes.find(id);
    if (it != recipes.end()) {
        return it->second;
    }
    return Recipe();
}

// ==================== MainWindow методы ====================
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      preparation_time(0),
      current_progress(0)
{
    machine.initialize_recipes();
    setup_ui();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setup_ui()
{
    setWindowTitle("Кофемашина");
    setFixedSize(800, 600);

    QWidget *central_widget = new QWidget(this);
    setCentralWidget(central_widget);

    QVBoxLayout *main_layout = new QVBoxLayout(central_widget);
    tab_widget = new QTabWidget(this);
    main_layout->addWidget(tab_widget);

    setup_standard_tab();
    setup_custom_tab();
    setup_create_tab();
    setup_settings_tab();

    progress_bar = new QProgressBar();
    progress_bar->setVisible(false);
    main_layout->addWidget(progress_bar);

    progress_timer = new QTimer(this);

    connect_signals();
    refresh_custom_recipes();
    on_settings_changed();
}

void MainWindow::setup_standard_tab() {
    QWidget *standard_tab = new QWidget();
    QVBoxLayout *standard_layout = new QVBoxLayout(standard_tab);

    QLabel *standard_label = new QLabel("Выберите стандартный напиток:");
    standard_layout->addWidget(standard_label);

    standard_recipes_list = new QListWidget();
    QMap<int, QString> standard_recipes = machine.get_standard_recipes();
    for (auto it = standard_recipes.begin(); it != standard_recipes.end(); ++it) {
        QListWidgetItem *item = new QListWidgetItem(it.value());
        item->setData(Qt::UserRole, it.key());
        standard_recipes_list->addItem(item);
    }
    standard_layout->addWidget(standard_recipes_list);

    recipe_info_text = new QTextEdit();
    recipe_info_text->setReadOnly(true);
    recipe_info_text->setMaximumHeight(150);
    standard_layout->addWidget(recipe_info_text);

    prepare_standard_btn = new QPushButton("Приготовить выбранный напиток");
    standard_layout->addWidget(prepare_standard_btn);

    tab_widget->addTab(standard_tab, "Стандартные напитки");
}

void MainWindow::setup_custom_tab() {
    QWidget *custom_tab = new QWidget();
    QVBoxLayout *custom_layout = new QVBoxLayout(custom_tab);

    QLabel *custom_label = new QLabel("Выберите кастомный напиток:");
    custom_layout->addWidget(custom_label);

    custom_recipes_list = new QListWidget();
    custom_layout->addWidget(custom_recipes_list);

    prepare_custom_btn = new QPushButton("Приготовить выбранный напиток");
    custom_layout->addWidget(prepare_custom_btn);

    tab_widget->addTab(custom_tab, "Кастомные напитки");
}

void MainWindow::setup_create_tab() {
    QWidget *create_tab = new QWidget();
    QGridLayout *create_layout = new QGridLayout(create_tab);

    create_layout->addWidget(new QLabel("Название рецепта:"), 0, 0);
    recipe_name_edit = new QLineEdit();
    create_layout->addWidget(recipe_name_edit, 0, 1);

    create_layout->addWidget(new QLabel("Описание:"), 1, 0);
    recipe_desc_edit = new QTextEdit();
    recipe_desc_edit->setMaximumHeight(80);
    create_layout->addWidget(recipe_desc_edit, 1, 1);

    QGroupBox *ingredients_group = new QGroupBox("Добавить ингредиент");
    QHBoxLayout *ingredients_layout = new QHBoxLayout(ingredients_group);

    ingredients_layout->addWidget(new QLabel("Тип:"));
    ingredient_type_combo = new QComboBox();
    ingredient_type_combo->addItems({"Сухой", "Мокрый"});
    ingredients_layout->addWidget(ingredient_type_combo);

    ingredients_layout->addWidget(new QLabel("Название:"));
    ingredient_name_edit = new QLineEdit();
    ingredients_layout->addWidget(ingredient_name_edit);

    ingredients_layout->addWidget(new QLabel("Время (сек):"));
    ingredient_time_spin = new QSpinBox();
    ingredient_time_spin->setRange(1, 60);
    ingredients_layout->addWidget(ingredient_time_spin);

    add_ingredient_btn = new QPushButton("Добавить");
    ingredients_layout->addWidget(add_ingredient_btn);

    create_layout->addWidget(ingredients_group, 2, 0, 1, 2);

    QHBoxLayout *ingredients_lists_layout = new QHBoxLayout();

    QVBoxLayout *dry_layout = new QVBoxLayout();
    dry_layout->addWidget(new QLabel("Сухие ингредиенты:"));
    dry_ingredients_list = new QListWidget();
    dry_layout->addWidget(dry_ingredients_list);

    QVBoxLayout *wet_layout = new QVBoxLayout();
    wet_layout->addWidget(new QLabel("Мокрые ингредиенты:"));
    wet_ingredients_list = new QListWidget();
    wet_layout->addWidget(wet_ingredients_list);

    ingredients_lists_layout->addLayout(dry_layout);
    ingredients_lists_layout->addLayout(wet_layout);

    create_layout->addLayout(ingredients_lists_layout, 3, 0, 1, 2);

    create_recipe_btn = new QPushButton("Создать рецепт");
    create_layout->addWidget(create_recipe_btn, 4, 0, 1, 2);

    tab_widget->addTab(create_tab, "Создать рецепт");
}

void MainWindow::setup_settings_tab() {
    QWidget *settings_tab = new QWidget();
    QGridLayout *settings_layout = new QGridLayout(settings_tab);

    settings_layout->addWidget(new QLabel("Крепость:"), 0, 0);
    strength_combo = new QComboBox();
    strength_combo->addItems({"слабый", "средний", "крепкий"});
    strength_combo->setCurrentText("средний");
    settings_layout->addWidget(strength_combo, 0, 1);

    settings_layout->addWidget(new QLabel("Температура (°C):"), 1, 0);
    temperature_spin = new QSpinBox();
    temperature_spin->setRange(60, 90);
    temperature_spin->setValue(75);
    settings_layout->addWidget(temperature_spin, 1, 1);

    settings_layout->addWidget(new QLabel("Сахар (ложек):"), 2, 0);
    sugar_spin = new QSpinBox();
    sugar_spin->setRange(0, 5);
    sugar_spin->setValue(0);
    settings_layout->addWidget(sugar_spin, 2, 1);

    tab_widget->addTab(settings_tab, "Настройки");
}

void MainWindow::connect_signals() {
    connect(standard_recipes_list, &QListWidget::itemSelectionChanged,
            this, &MainWindow::on_standard_recipe_selected);
    connect(prepare_standard_btn, &QPushButton::clicked,
            this, &MainWindow::on_prepare_standard_drink_clicked);
    connect(prepare_custom_btn, &QPushButton::clicked,
            this, &MainWindow::on_prepare_custom_drink_clicked);
    connect(add_ingredient_btn, &QPushButton::clicked,
            this, &MainWindow::on_add_ingredient_clicked);
    connect(create_recipe_btn, &QPushButton::clicked,
            this, &MainWindow::on_create_recipe_clicked);
    connect(strength_combo, &QComboBox::currentTextChanged,
            this, &MainWindow::on_settings_changed);
    connect(temperature_spin, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &MainWindow::on_settings_changed);
    connect(sugar_spin, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &MainWindow::on_settings_changed);
    connect(progress_timer, &QTimer::timeout,
            this, &MainWindow::update_progress);
}

void MainWindow::on_standard_recipe_selected() {
    QList<QListWidgetItem*> selected = standard_recipes_list->selectedItems();
    if (selected.isEmpty()) return;

    int recipe_id = selected.first()->data(Qt::UserRole).toInt();
    Recipe recipe = machine.get_recipe(recipe_id);
    recipe_info_text->setText(build_recipe_info_text(recipe));
}

QString MainWindow::build_recipe_info_text(const Recipe& recipe) const {
    QString info = QString("Название: %1\nОписание: %2\n\nИнгредиенты:\n")
                   .arg(recipe.name).arg(recipe.description);

    for (const auto& dry : recipe.dry_ingredients) {
        info += dry.show() + "\n";
    }
    for (const auto& wet : recipe.wet_ingredients) {
        info += wet.show() + "\n";
    }

    return info;
}

void MainWindow::refresh_custom_recipes() {
    custom_recipes_list->clear();
    QMap<int, QString> custom_recipes = machine.get_custom_recipes();
    for (auto it = custom_recipes.begin(); it != custom_recipes.end(); ++it) {
        QListWidgetItem *item = new QListWidgetItem(it.value());
        item->setData(Qt::UserRole, it.key());
        custom_recipes_list->addItem(item);
    }
}

void MainWindow::on_custom_recipe_selected() {
    refresh_custom_recipes();
}

void MainWindow::on_add_ingredient_clicked() {
    QString name = ingredient_name_edit->text().trimmed();
    int time = ingredient_time_spin->value();
    QString type = ingredient_type_combo->currentText();

    if (name.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите название ингредиента");
        return;
    }

    QString display_text = QString("%1 (%2 сек)").arg(name).arg(time);

    if (type == "Сухой") {
        dry_ingredients_list->addItem(display_text);
    } else {
        wet_ingredients_list->addItem(display_text);
    }

    ingredient_name_edit->clear();
    ingredient_name_edit->setFocus();
}

void MainWindow::on_create_recipe_clicked() {
    QString name = recipe_name_edit->text().trimmed();
    QString description = recipe_desc_edit->toPlainText().trimmed();

    if (name.isEmpty() || description.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Заполните название и описание рецепта");
        return;
    }

    QList<QPair<QString, int>> dry_ingredients;
    for (int i = 0; i < dry_ingredients_list->count(); ++i) {
        QString text = dry_ingredients_list->item(i)->text();
        QString ing_name = text.split(" (").first();
        int time = text.split(" (").last().split(" сек)").first().toInt();
        dry_ingredients.append(qMakePair(ing_name, time));
    }

    QList<QPair<QString, int>> wet_ingredients;
    for (int i = 0; i < wet_ingredients_list->count(); ++i) {
        QString text = wet_ingredients_list->item(i)->text();
        QString ing_name = text.split(" (").first();
        int time = text.split(" (").last().split(" сек)").first().toInt();
        wet_ingredients.append(qMakePair(ing_name, time));
    }

    QString result = machine.create_custom_recipe(name, description, dry_ingredients, wet_ingredients);
    QMessageBox::information(this, "Успех", result);

    recipe_name_edit->clear();
    recipe_desc_edit->clear();
    dry_ingredients_list->clear();
    wet_ingredients_list->clear();

    refresh_custom_recipes();
}

void MainWindow::on_prepare_standard_drink_clicked() {
    QList<QListWidgetItem*> selected = standard_recipes_list->selectedItems();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Выберите рецепт");
        return;
    }

    int recipe_id = selected.first()->data(Qt::UserRole).toInt();
    int total_time = 0;
    QString result = machine.prepare_recipe(recipe_id, current_settings, total_time);

    QMessageBox::information(this, "Приготовление напитка", result);
    show_preparation_progress(total_time);
}

void MainWindow::on_prepare_custom_drink_clicked() {
    QList<QListWidgetItem*> selected = custom_recipes_list->selectedItems();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Выберите рецепт");
        return;
    }

    int recipe_id = selected.first()->data(Qt::UserRole).toInt();
    int total_time = 0;
    QString result = machine.prepare_recipe(recipe_id, current_settings, total_time);

    QMessageBox::information(this, "Приготовление напитка", result);
    show_preparation_progress(total_time);
}

void MainWindow::on_settings_changed() {
    current_settings.set_strength(strength_combo->currentText());
    current_settings.set_temperature(temperature_spin->value());
    current_settings.set_sugar(sugar_spin->value());
}

void MainWindow::show_preparation_progress(int total_time) {
    preparation_time = total_time;
    current_progress = 0;
    progress_bar->setVisible(true);
    progress_bar->setRange(0, total_time);
    progress_bar->setValue(0);
    progress_timer->start(1000); // Обновляем каждую секунду
}

void MainWindow::update_progress() {
    current_progress++;
    progress_bar->setValue(current_progress);

    if (current_progress >= preparation_time) {
        progress_timer->stop();
        progress_bar->setVisible(false);
        QMessageBox::information(this, "Готово", "Напиток готов! Приятного аппетита!");
    }
}