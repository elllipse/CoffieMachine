#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , preparationTime(0)
    , currentProgress(0)
{
    machine.initialize_recipes();
    setupUI();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    setWindowTitle("Кофемашина");
    setFixedSize(800, 600);

    // Создаем центральный виджет и layout
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    // Создаем табы
    tabWidget = new QTabWidget(this);
    mainLayout->addWidget(tabWidget);

    // === ВКЛАДКА 1: Стандартные напитки ===
    QWidget *standardTab = new QWidget();
    QVBoxLayout *standardLayout = new QVBoxLayout(standardTab);

    QLabel *standardLabel = new QLabel("Выберите стандартный напиток:");
    standardLayout->addWidget(standardLabel);

    standardRecipesList = new QListWidget();
    QMap<int, QString> standardRecipes = machine.get_standard_recipes();
    for (auto it = standardRecipes.begin(); it != standardRecipes.end(); ++it) {
        QListWidgetItem *item = new QListWidgetItem(it.value());
        item->setData(Qt::UserRole, it.key());
        standardRecipesList->addItem(item);
    }
    standardLayout->addWidget(standardRecipesList);

    recipeInfoText = new QTextEdit();
    recipeInfoText->setReadOnly(true);
    recipeInfoText->setMaximumHeight(150);
    standardLayout->addWidget(recipeInfoText);

    prepareStandardBtn = new QPushButton("Приготовить выбранный напиток");
    standardLayout->addWidget(prepareStandardBtn);

    // === ВКЛАДКА 2: Кастомные напитки ===
    QWidget *customTab = new QWidget();
    QVBoxLayout *customLayout = new QVBoxLayout(customTab);

    QLabel *customLabel = new QLabel("Выберите кастомный напиток:");
    customLayout->addWidget(customLabel);

    customRecipesList = new QListWidget();
    customLayout->addWidget(customRecipesList);

    prepareCustomBtn = new QPushButton("Приготовить выбранный напиток");
    customLayout->addWidget(prepareCustomBtn);

    // === ВКЛАДКА 3: Создание рецепта ===
    QWidget *createTab = new QWidget();
    QGridLayout *createLayout = new QGridLayout(createTab);

    createLayout->addWidget(new QLabel("Название рецепта:"), 0, 0);
    recipeNameEdit = new QLineEdit();
    createLayout->addWidget(recipeNameEdit, 0, 1);

    createLayout->addWidget(new QLabel("Описание:"), 1, 0);
    recipeDescEdit = new QTextEdit();
    recipeDescEdit->setMaximumHeight(80);
    createLayout->addWidget(recipeDescEdit, 1, 1);

    // Группа для добавления ингредиентов
    QGroupBox *ingredientsGroup = new QGroupBox("Добавить ингредиент");
    QHBoxLayout *ingredientsLayout = new QHBoxLayout(ingredientsGroup);

    ingredientsLayout->addWidget(new QLabel("Тип:"));
    ingredientTypeCombo = new QComboBox();
    ingredientTypeCombo->addItems({"Сухой", "Мокрый"});
    ingredientsLayout->addWidget(ingredientTypeCombo);

    ingredientsLayout->addWidget(new QLabel("Название:"));
    ingredientNameEdit = new QLineEdit();
    ingredientsLayout->addWidget(ingredientNameEdit);

    ingredientsLayout->addWidget(new QLabel("Время (сек):"));
    ingredientTimeSpin = new QSpinBox();
    ingredientTimeSpin->setRange(1, 60);
    ingredientsLayout->addWidget(ingredientTimeSpin);

    addIngredientBtn = new QPushButton("Добавить");
    ingredientsLayout->addWidget(addIngredientBtn);

    createLayout->addWidget(ingredientsGroup, 2, 0, 1, 2);

    // Списки ингредиентов
    QHBoxLayout *ingredientsListsLayout = new QHBoxLayout();

    QVBoxLayout *dryLayout = new QVBoxLayout();
    dryLayout->addWidget(new QLabel("Сухие ингредиенты:"));
    dryIngredientsList = new QListWidget();
    dryLayout->addWidget(dryIngredientsList);

    QVBoxLayout *wetLayout = new QVBoxLayout();
    wetLayout->addWidget(new QLabel("Мокрые ингредиенты:"));
    wetIngredientsList = new QListWidget();
    wetLayout->addWidget(wetIngredientsList);

    ingredientsListsLayout->addLayout(dryLayout);
    ingredientsListsLayout->addLayout(wetLayout);

    createLayout->addLayout(ingredientsListsLayout, 3, 0, 1, 2);

    createRecipeBtn = new QPushButton("Создать рецепт");
    createLayout->addWidget(createRecipeBtn, 4, 0, 1, 2);

    // === ВКЛАДКА 4: Настройки ===
    QWidget *settingsTab = new QWidget();
    QGridLayout *settingsLayout = new QGridLayout(settingsTab);

    settingsLayout->addWidget(new QLabel("Крепость:"), 0, 0);
    strengthCombo = new QComboBox();
    strengthCombo->addItems({"слабый", "средний", "крепкий"});
    strengthCombo->setCurrentText("средний");
    settingsLayout->addWidget(strengthCombo, 0, 1);

    settingsLayout->addWidget(new QLabel("Температура (°C):"), 1, 0);
    temperatureSpin = new QSpinBox();
    temperatureSpin->setRange(60, 90);
    temperatureSpin->setValue(75);
    settingsLayout->addWidget(temperatureSpin, 1, 1);

    settingsLayout->addWidget(new QLabel("Сахар (ложек):"), 2, 0);
    sugarSpin = new QSpinBox();
    sugarSpin->setRange(0, 5);
    sugarSpin->setValue(0);
    settingsLayout->addWidget(sugarSpin, 2, 1);

    // Прогресс бар
    progressBar = new QProgressBar();
    progressBar->setVisible(false);
    mainLayout->addWidget(progressBar);

    progressTimer = new QTimer(this);

    // Добавляем табы
    tabWidget->addTab(standardTab, "Стандартные напитки");
    tabWidget->addTab(customTab, "Кастомные напитки");
    tabWidget->addTab(createTab, "Создать рецепт");
    tabWidget->addTab(settingsTab, "Настройки");

    // Подключаем сигналы
    connect(standardRecipesList, &QListWidget::itemSelectionChanged, this, &MainWindow::on_standardRecipeSelected);
    connect(prepareStandardBtn, &QPushButton::clicked, this, &MainWindow::onPrepareStandardDrinkClicked);
    connect(prepareCustomBtn, &QPushButton::clicked, this, &MainWindow::onPrepareCustomDrinkClicked);
    connect(addIngredientBtn, &QPushButton::clicked, this, &MainWindow::on_addIngredientClicked);
    connect(createRecipeBtn, &QPushButton::clicked, this, &MainWindow::onCreateRecipeClicked);
    connect(strengthCombo, &QComboBox::currentTextChanged, this, &MainWindow::on_settingsChanged);
    connect(temperatureSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::on_settingsChanged);
    connect(sugarSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::on_settingsChanged);
    connect(progressTimer, &QTimer::timeout, this, &MainWindow::updateProgress);

    // Обновляем список кастомных рецептов
    refreshCustomRecipes();
    on_settingsChanged();
}

void MainWindow::on_standardRecipeSelected()
{
    QList<QListWidgetItem*> selected = standardRecipesList->selectedItems();
    if (selected.isEmpty()) return;

    int recipeId = selected.first()->data(Qt::UserRole).toInt();
    Recipe recipe = machine.get_recipe(recipeId);

    QString info = QString("Название: %1\nОписание: %2\n\nИнгредиенты:\n").arg(recipe.name).arg(recipe.description);

    for (const auto& dry : recipe.dry_ingredients) {
        info += dry.show() + "\n";
    }
    for (const auto& wet : recipe.wet_ingredients) {
        info += wet.show() + "\n";
    }

    recipeInfoText->setText(info);
}

void MainWindow::refreshCustomRecipes()
{
    customRecipesList->clear();
    QMap<int, QString> customRecipes = machine.get_custom_recipes();
    for (auto it = customRecipes.begin(); it != customRecipes.end(); ++it) {
        QListWidgetItem *item = new QListWidgetItem(it.value());
        item->setData(Qt::UserRole, it.key());
        customRecipesList->addItem(item);
    }
}

void MainWindow::on_customRecipeSelected()
{
    refreshCustomRecipes();
}

void MainWindow::on_addIngredientClicked()
{
    QString name = ingredientNameEdit->text().trimmed();
    int time = ingredientTimeSpin->value();
    QString type = ingredientTypeCombo->currentText();

    if (name.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите название ингредиента");
        return;
    }

    QString displayText = QString("%1 (%2 сек)").arg(name).arg(time);

    if (type == "Сухой") {
        dryIngredientsList->addItem(displayText);
    } else {
        wetIngredientsList->addItem(displayText);
    }

    ingredientNameEdit->clear();
    ingredientNameEdit->setFocus();
}

void MainWindow::onCreateRecipeClicked()
{
    QString name = recipeNameEdit->text().trimmed();
    QString description = recipeDescEdit->toPlainText().trimmed();

    if (name.isEmpty() || description.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Заполните название и описание рецепта");
        return;
    }

    // Собираем сухие ингредиенты
    QList<QPair<QString, int>> dryIngredients;
    for (int i = 0; i < dryIngredientsList->count(); ++i) {
        QString text = dryIngredientsList->item(i)->text();
        QString ingName = text.split(" (").first();
        int time = text.split(" (").last().split(" сек)").first().toInt();
        dryIngredients.append(qMakePair(ingName, time));
    }

    // Собираем мокрые ингредиенты
    QList<QPair<QString, int>> wetIngredients;
    for (int i = 0; i < wetIngredientsList->count(); ++i) {
        QString text = wetIngredientsList->item(i)->text();
        QString ingName = text.split(" (").first();
        int time = text.split(" (").last().split(" сек)").first().toInt();
        wetIngredients.append(qMakePair(ingName, time));
    }

    QString result = machine.create_custom_recipe(name, description, dryIngredients, wetIngredients);
    QMessageBox::information(this, "Успех", result);

    // Очищаем форму
    recipeNameEdit->clear();
    recipeDescEdit->clear();
    dryIngredientsList->clear();
    wetIngredientsList->clear();

    // Обновляем список кастомных рецептов
    refreshCustomRecipes();
}

void MainWindow::onPrepareStandardDrinkClicked()
{
    QList<QListWidgetItem*> selected = standardRecipesList->selectedItems();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Выберите рецепт");
        return;
    }

    int recipeId = selected.first()->data(Qt::UserRole).toInt();
    int totalTime = 0;
    QString result = machine.prepare_recipe(recipeId, currentSettings, totalTime);

    QMessageBox::information(this, "Приготовление напитка", result);
    showPreparationProgress(totalTime);
}

void MainWindow::onPrepareCustomDrinkClicked()
{
    QList<QListWidgetItem*> selected = customRecipesList->selectedItems();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Выберите рецепт");
        return;
    }

    int recipeId = selected.first()->data(Qt::UserRole).toInt();
    int totalTime = 0;
    QString result = machine.prepare_recipe(recipeId, currentSettings, totalTime);

    QMessageBox::information(this, "Приготовление напитка", result);
    showPreparationProgress(totalTime);
}

void MainWindow::on_settingsChanged()
{
    currentSettings.set_strength(strengthCombo->currentText());
    currentSettings.set_temperature(temperatureSpin->value());
    currentSettings.set_sugar(sugarSpin->value());
}

void MainWindow::showPreparationProgress(int totalTime)
{
    preparationTime = totalTime;
    currentProgress = 0;
    progressBar->setVisible(true);
    progressBar->setRange(0, totalTime);
    progressBar->setValue(0);
    progressTimer->start(1000); // Обновляем каждую секунду
}

void MainWindow::updateProgress()
{
    currentProgress++;
    progressBar->setValue(currentProgress);

    if (currentProgress >= preparationTime) {
        progressTimer->stop();
        progressBar->setVisible(false);
        QMessageBox::information(this, "Готово", "Напиток готов! Приятного аппетита!");
    }
}