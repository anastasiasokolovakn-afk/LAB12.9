#include "pch.h"
#include "CppUnitTest.h"
#include "../LAB12.9/LAB12.9.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestInsertAndCount)
		{
			Node* root = NULL;

			root = insertBST(root, 10);
			root = insertBST(root, 5);
			root = insertBST(root, 15);

			Assert::AreEqual(3, countNodes(root));

			deleteSubtree(root);
		}

		TEST_METHOD(TestDeleteLeaf)
		{
			Node* root = NULL;

			root = insertBST(root, 10);
			root = insertBST(root, 5);
			root = insertBST(root, 15);

			root = deleteLeaf(root, 5);

			Assert::AreEqual(2, countNodes(root));
			Assert::IsNull(root->left);

			deleteSubtree(root);
		}

		TEST_METHOD(TestDeleteOneChild)
		{
			Node* root = NULL;

			root = insertBST(root, 10);
			root = insertBST(root, 5);
			root = insertBST(root, 3);

			root = deleteOneChild(root, 5);

			Assert::AreEqual(2, countNodes(root));
			Assert::AreEqual(3, root->left->info);

			deleteSubtree(root);
		}

		TEST_METHOD(TestDeleteTwoChildren)
		{
			Node* root = NULL;

			root = insertBST(root, 10);
			root = insertBST(root, 5);
			root = insertBST(root, 15);
			root = insertBST(root, 12);
			root = insertBST(root, 20);

			root = deleteTwoChildren(root, 15);

			Assert::AreEqual(4, countNodes(root));

			deleteSubtree(root);
		}

		TEST_METHOD(TestBalanceBST)
		{
			Node* root = NULL;

			root = insertBST(root, 1);
			root = insertBST(root, 2);
			root = insertBST(root, 3);
			root = insertBST(root, 4);
			root = insertBST(root, 5);

			root = balanceBST(root);
			Assert::AreEqual(3, root->info);

			deleteSubtree(root);
		}

		TEST_METHOD(TestDeleteBranch)
		{
			Node* root = NULL;

			root = insertBST(root, 10);
			root = insertBST(root, 5);
			root = insertBST(root, 3);
			root = insertBST(root, 15);

			root = deleteBranch(root, 5);

			Assert::AreEqual(2, countNodes(root));
			Assert::IsNull(root->left);

			deleteSubtree(root);
		}
	};
}
