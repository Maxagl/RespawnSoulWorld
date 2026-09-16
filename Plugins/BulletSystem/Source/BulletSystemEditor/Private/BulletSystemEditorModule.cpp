#include "BSComponentStruct.h"
#include "IDetailChildrenBuilder.h"
#include "InstancedStructDetails.h"
#include "Modules/ModuleManager.h"
#include "PropertyEditorModule.h"
#include "PropertyHandle.h"
#include "StructUtils/InstancedStruct.h"

DEFINE_LOG_CATEGORY_STATIC(LogBulletSystemEditor, Log, All);

namespace
{
	class FBSComponentConfigIdentifier final : public IPropertyTypeIdentifier
	{
	public:
		virtual bool IsPropertyTypeCustomized(const IPropertyHandle& PropertyHandle) const override
		{
			// GetMetaData also resolves metadata on the owning array for array elements.
			static const FName BaseStructKey(TEXT("BaseStruct"));
			return PropertyHandle.GetMetaData(BaseStructKey) == FBSComponentConfig::StaticStruct()->GetPathName();
		}
	};

	class FBSComponentConfigDataDetails final : public FInstancedStructDataDetails
	{
	public:
		explicit FBSComponentConfigDataDetails(TSharedRef<IPropertyHandle> PropertyHandle)
			: FInstancedStructDataDetails(PropertyHandle)
		{
		}

		// Work around the UE 5.8.2 DataTable crash in Tick -> GetInstanceTypes.
		// Keep the native property-change callbacks. The native struct picker also
		// requests a details refresh after changing the type, without polling each frame.
		virtual bool RequiresTick() const override { return false; }
		virtual void Tick(float DeltaTime) override {}
	};

	class FBSComponentConfigDetails final : public FInstancedStructDetails
	{
	public:
		static TSharedRef<IPropertyTypeCustomization> MakeInstance()
		{
			return MakeShared<FBSComponentConfigDetails>();
		}

		virtual void CustomizeChildren(TSharedRef<IPropertyHandle> PropertyHandle,
			IDetailChildrenBuilder& ChildBuilder, IPropertyTypeCustomizationUtils& CustomizationUtils) override
		{
			ChildBuilder.AddCustomBuilder(MakeShared<FBSComponentConfigDataDetails>(PropertyHandle));
		}
	};
} // namespace

class FBulletSystemEditorModule final : public IModuleInterface
{
public:
	virtual void StartupModule() override
	{
		// Register after the engine's default customization, and keep it as the
		// fallback for every FInstancedStruct that does not match our identifier.
		FModuleManager::LoadModuleChecked<IModuleInterface>(TEXT("StructUtilsEditor"));

		FPropertyEditorModule& PropertyEditor = FModuleManager::LoadModuleChecked<FPropertyEditorModule>(TEXT("PropertyEditor"));
		ConfigIdentifier = MakeShared<FBSComponentConfigIdentifier>();

		PropertyEditor.RegisterCustomPropertyTypeLayout(
            FInstancedStruct::StaticStruct()->GetFName(),
			FOnGetPropertyTypeCustomizationInstance::CreateStatic(&FBSComponentConfigDetails::MakeInstance),
			ConfigIdentifier);

		PropertyEditor.NotifyCustomizationModuleChanged();
		UE_LOG(LogBulletSystemEditor, Log, TEXT("Enabled bullet config details workaround (no per-frame struct polling)."));
	}

	virtual void ShutdownModule() override
	{
		if (ConfigIdentifier.IsValid())
		{
			if (FPropertyEditorModule* PropertyEditor =
					FModuleManager::GetModulePtr<FPropertyEditorModule>(TEXT("PropertyEditor")))
			{
				PropertyEditor->UnregisterCustomPropertyTypeLayout(
					TEXT("InstancedStruct"), ConfigIdentifier);
				PropertyEditor->NotifyCustomizationModuleChanged();
			}
			ConfigIdentifier.Reset();
		}
	}

private:
	TSharedPtr<IPropertyTypeIdentifier> ConfigIdentifier;
};

IMPLEMENT_MODULE(FBulletSystemEditorModule, BulletSystemEditor)
