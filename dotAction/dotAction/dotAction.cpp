#include "dotAction.hpp"
using namespace NXOpen;
using namespace NXOpen::BlockStyler;

Session* (dotAction::theSession) = NULL;
UI* (dotAction::theUI) = NULL;
dotAction::dotAction()
{
    try
    {
        // Initialize the NX Open C++ API environment
        dotAction::theSession = NXOpen::Session::GetSession();
        dotAction::theUI = UI::GetUI();
        theDlxFileName = "dotAction.dlx";
        theDialog = dotAction::theUI->CreateDialog(theDlxFileName);
        // Registration of callback functions
        theDialog->AddApplyHandler(make_callback(this, &dotAction::apply_cb));
        theDialog->AddOkHandler(make_callback(this, &dotAction::ok_cb));
        theDialog->AddUpdateHandler(make_callback(this, &dotAction::update_cb));
        theDialog->AddInitializeHandler(make_callback(this, &dotAction::initialize_cb));
        theDialog->AddDialogShownHandler(make_callback(this, &dotAction::dialogShown_cb));
    }
    catch (exception& ex)
    {
        //---- Enter your exception handling code here -----
        throw;
    }
}

dotAction::~dotAction()
{
    if (theDialog != NULL)
    {
        delete theDialog;
        theDialog = NULL;
    }
}

extern "C" DllExport void  ufusr(char* param, int* retcod, int param_len)
{
    dotAction* thedotAction = NULL;
    try
    {
        thedotAction = new dotAction();
        // The following method shows the dialog immediately
        thedotAction->Launch();
    }
    catch (exception& ex)
    {
        //---- Enter your exception handling code here -----
        dotAction::theUI->NXMessageBox()->Show("Block Styler", NXOpen::NXMessageBox::DialogTypeError, ex.what());
    }
    if (thedotAction != NULL)
    {
        delete thedotAction;
        thedotAction = NULL;
    }
}

extern "C" DllExport int ufusr_ask_unload()
{
    //return (int)Session::LibraryUnloadOptionExplicitly;
    return (int)Session::LibraryUnloadOptionImmediately;
    //return (int)Session::LibraryUnloadOptionAtTermination;
}

extern "C" DllExport void ufusr_cleanup(void)
{
    try
    {
        //---- Enter your callback code here -----
    }
    catch (exception& ex)
    {
        //---- Enter your exception handling code here -----
        dotAction::theUI->NXMessageBox()->Show("Block Styler", NXOpen::NXMessageBox::DialogTypeError, ex.what());
    }
}

NXOpen::BlockStyler::BlockDialog::DialogResponse dotAction::Launch()
{
    NXOpen::BlockStyler::BlockDialog::DialogResponse dialogResponse = NXOpen::BlockStyler::BlockDialog::DialogResponse::DialogResponseInvalid;
    try
    {
        dialogResponse = theDialog->Launch();
    }
    catch (exception& ex)
    {
        //---- Enter your exception handling code here -----
        dotAction::theUI->NXMessageBox()->Show("Block Styler", NXOpen::NXMessageBox::DialogTypeError, ex.what());
    }
    return dialogResponse;
}

void dotAction::initialize_cb()
{
    try
    {
        methodGroup = dynamic_cast<NXOpen::BlockStyler::Group*>(theDialog->TopBlock()->FindBlock("methodGroup"));
        moveButton = dynamic_cast<NXOpen::BlockStyler::Button*>(theDialog->TopBlock()->FindBlock("moveButton"));
        copyButton = dynamic_cast<NXOpen::BlockStyler::Button*>(theDialog->TopBlock()->FindBlock("copyButton"));
        objSeclectGroup = dynamic_cast<NXOpen::BlockStyler::Group*>(theDialog->TopBlock()->FindBlock("objSeclectGroup"));
        selectObject = dynamic_cast<NXOpen::BlockStyler::SelectObject*>(theDialog->TopBlock()->FindBlock("selectObject"));
        paraGroup = dynamic_cast<NXOpen::BlockStyler::Group*>(theDialog->TopBlock()->FindBlock("paraGroup"));
        rotationAngle = dynamic_cast<NXOpen::BlockStyler::AngularDimension*>(theDialog->TopBlock()->FindBlock("rotationAngle"));
        modelSelect = dynamic_cast<NXOpen::BlockStyler::Enumeration*>(theDialog->TopBlock()->FindBlock("modelSelect"));
        vector0 = dynamic_cast<NXOpen::BlockStyler::SpecifyVector*>(theDialog->TopBlock()->FindBlock("vector0"));
        pointOfDefault = dynamic_cast<NXOpen::BlockStyler::SpecifyPoint*>(theDialog->TopBlock()->FindBlock("pointOfDefault"));
        pointOfAssign = dynamic_cast<NXOpen::BlockStyler::SpecifyPoint*>(theDialog->TopBlock()->FindBlock("pointOfAssign"));
        rotationAxisGroup = dynamic_cast<NXOpen::BlockStyler::Group*>(theDialog->TopBlock()->FindBlock("rotationAxisGroup"));
        set_X = dynamic_cast<NXOpen::BlockStyler::Button*>(theDialog->TopBlock()->FindBlock("set_X"));
        set_Y = dynamic_cast<NXOpen::BlockStyler::Button*>(theDialog->TopBlock()->FindBlock("set_Y"));
        set_Z = dynamic_cast<NXOpen::BlockStyler::Button*>(theDialog->TopBlock()->FindBlock("set_Z"));
        UpdateModelSelectionUI();
    }
    catch (exception& ex)
    {
        //---- Enter your exception handling code here -----
        dotAction::theUI->NXMessageBox()->Show("Block Styler", NXOpen::NXMessageBox::DialogTypeError, ex.what());
    }
}

void dotAction::dialogShown_cb()
{
    try
    {
        //---- Enter your callback code here -----
    }
    catch (exception& ex)
    {
        //---- Enter your exception handling code here -----
        dotAction::theUI->NXMessageBox()->Show("Block Styler", NXOpen::NXMessageBox::DialogTypeError, ex.what());
    }
}

int dotAction::apply_cb() {
    int errorCode = 0;
    try {
        // 当点击确定时，默认执行移动逻辑（或者根据你的 UI 状态判断）
        
    }
    catch (exception& ex) {
        errorCode = 1;
        dotAction::theUI->NXMessageBox()->Show("Block Styler", NXOpen::NXMessageBox::DialogTypeError, ex.what());
    }
    return errorCode;
}

int dotAction::update_cb(NXOpen::BlockStyler::UIBlock* block)
{
    try
    {
        if (block == moveButton)
        {
            ExecuteRotateMove();
        }
        else if (block == copyButton)
        {
            ExecuteRotateCopy();
        }
        else if (block == selectObject)
        {
            //---------Enter your code here-----------
        }
        else if (block == rotationAngle)
        {
            //---------Enter your code here-----------
        }
        else if (block == modelSelect)
        {
            UpdateModelSelectionUI();
        }
        else if (block == vector0)
        {
            //---------Enter your code here-----------
        }
        else if (block == pointOfDefault)
        {
            //---------Enter your code here-----------
        }
        else if (block == pointOfAssign)
        {
            //---------Enter your code here-----------
        }
        else if (block == set_X)
        {
            SetAxis(1.0, 0, 0);
        }
        else if (block == set_Y)
        {
            SetAxis(0, 1.0, 0);
        }
        else if (block == set_Z)
        {
            SetAxis(0, 0, 1.0);
        }
    }
    catch (exception& ex)
    {
        //---- Enter your exception handling code here -----
        dotAction::theUI->NXMessageBox()->Show("Block Styler", NXOpen::NXMessageBox::DialogTypeError, ex.what());
    }
    return 0;
}

int dotAction::ok_cb()
{
    int errorCode = 0;
    try
    {
        errorCode = apply_cb();
    }
    catch (exception& ex)
    {
        //---- Enter your exception handling code here -----
        errorCode = 1;
        dotAction::theUI->NXMessageBox()->Show("Block Styler", NXOpen::NXMessageBox::DialogTypeError, ex.what());
    }
    return errorCode;
}

void dotAction::UpdateModelSelectionUI()
{
    PropertyList* props = GetBlockProperties("modelSelect");
    int selectIndex = 0;
    int selectedIndex = props->GetEnum("Value");
    if (selectedIndex == 0)
    {
        pointOfDefault->SetShow(true);
        rotationAxisGroup->SetShow(true);
        pointOfAssign->SetShow(false);
        vector0->SetShow(false);
    }
    else if (selectedIndex == 1)
    {
        pointOfAssign->SetShow(true);
        vector0->SetShow(true);
        pointOfDefault->SetShow(false);
        rotationAxisGroup->SetShow(false);
    }
}

void dotAction::SetAxis(double x, double y, double z) {
    NXOpen::Vector3d Axis = { x,y,z };
    vector0->SetVector(Axis);
}

vector<NXOpen::NXObject*> dotAction::GetSelectedObjects() {
    vector<NXObject*> selectedObjs;
    if (selectObject == nullptr) return selectedObjs;
    vector<TaggedObject*> taggedObjs = selectObject->GetSelectedObjects();
    for (auto obj : taggedObjs) {
        NXObject* nxObj = dynamic_cast<NXObject*>(obj);
        if (nxObj != nullptr) selectedObjs.push_back(nxObj);
    }
    return selectedObjs;
}

double dotAction::GetRotationAngleValue() {
    return (rotationAngle == nullptr) ? 0.0 : rotationAngle->Value();
}

NXOpen::Point3d dotAction::GetRotationPoint()
{
    // 获取 Enumeration 选中的索引
    int mode = modelSelect->GetProperties()->GetEnum("Value");

    if (mode == 0) {
        return pointOfDefault->Point();
    }
    else {
        return pointOfAssign->Point();
    }
}

Vector3d dotAction::GetRotationAxis() {
    return (vector0 == nullptr) ? Vector3d(0, 0, 1) : vector0->Vector();
}


void dotAction::ExecuteRotateLogic(bool isCopy) {
    if (!ValidateParameters()) return;
    NXOpen::Session* theSession = NXOpen::Session::GetSession();
    NXOpen::Part* workPart = theSession->Parts()->Work();
    NXString markName = isCopy ? "Rotate Copy" : "Rotate Move";
    Session::UndoMarkId markId = theSession->SetUndoMark(Session::MarkVisibilityVisible, markName);
    NXOpen::Features::MoveObjectBuilder* moveBuilder = nullptr;
    NXOpen::Point* originPt = nullptr; 
    try {
        moveBuilder = workPart->BaseFeatures()->CreateMoveObjectBuilder(nullptr);

        auto resMode = isCopy ?
            NXOpen::Features::MoveObjectBuilder::MoveObjectResultOptionsCopyOriginal :
            NXOpen::Features::MoveObjectBuilder::MoveObjectResultOptionsMoveOriginal;

        moveBuilder->SetMoveObjectResult(resMode);
        moveBuilder->ObjectToMoveObject()->Add(GetSelectedObjects());

        NXOpen::GeometricUtilities::ModlMotion* motion = moveBuilder->TransformMotion();
        motion->SetOption(NXOpen::GeometricUtilities::ModlMotion::OptionsAngle);

        Point3d p = GetRotationPoint();
        Vector3d v = GetRotationAxis();
        originPt = workPart->Points()->CreatePoint(p);
        NXOpen::Direction* nxDir = workPart->Directions()->CreateDirection(p, v, NXOpen::SmartObject::UpdateOptionWithinModeling);
        NXOpen::Axis* nxAxis = workPart->Axes()->CreateAxis(originPt, nxDir, NXOpen::SmartObject::UpdateOptionWithinModeling);

        motion->SetAngularAxis(nxAxis);
        motion->Angle()->SetValue(GetRotationAngleValue());

        moveBuilder->Commit();

        moveBuilder->Destroy();
        moveBuilder = nullptr;

        if (originPt != nullptr) {
            theSession->UpdateManager()->AddToDeleteList(originPt);
        }

        theSession->UpdateManager()->DoUpdate(markId);
    }
    catch (const NXOpen::NXException& ex) {
        theSession->UndoToMark(markId, NULL);
        dotAction::theUI->NXMessageBox()->Show("Error", NXOpen::NXMessageBox::DialogTypeError, ex.Message());
    }

    if (moveBuilder != nullptr) moveBuilder->Destroy();
}

void dotAction::ExecuteRotateMove() { ExecuteRotateLogic(false); }
void dotAction::ExecuteRotateCopy() { ExecuteRotateLogic(true); }

bool dotAction::ValidateParameters() {
    if (GetSelectedObjects().empty()) {
        theUI->NXMessageBox()->Show("提示", NXOpen::NXMessageBox::DialogTypeInformation, "请先选择要操作的对象！");
        return false;
    }
    // 删掉那个 rotPoint == 0 的检查，0,0,0 是合法坐标
    if (fabs(GetRotationAngleValue()) < 0.001) {
        theUI->NXMessageBox()->Show("提示", NXOpen::NXMessageBox::DialogTypeInformation, "请输入有效旋转角度！");
        return false;
    }
    return true;
}

PropertyList* dotAction::GetBlockProperties(const char* blockID) {
    return theDialog->GetBlockProperties(blockID);
}